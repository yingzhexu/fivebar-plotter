// 五连杆写字机  ESP32 主程序
// 开发板选 “ESP32 Dev Module”，Partition Scheme 选 “Huge APP”（要装蓝牙）。只用 ESP32 自带的库，不用另外安装。
#include <DNSServer.h>
#include <Preferences.h>
#include <WiFi.h>
#include <driver/mcpwm_prelude.h>
#include <esp_http_server.h>
#include <esp_partition.h>
#include <esp_system.h>
#include <esp_timer.h>
#include <esp_wifi.h>
#include "api.h"
#include "bt.h"
#include "web.h"
#include "hz.h"

static const int PINS[3] = {PIN_LEFT, PIN_RIGHT, PIN_LIFT};
static fb::Plotter plotter;
static SemaphoreHandle_t lock_;
static DNSServer dns;
static Preferences prefs;
static const char *note = "";
static bool autoAsm = false;   // 通电后自动进入安装模式，点“完成并归位”后取消

struct Guard {
  Guard() { xSemaphoreTake(lock_, portMAX_DELAY); }
  ~Guard() { xSemaphoreGive(lock_); }
};

// ---------- 舵机输出：50 Hz，用电机控制单元 MCPWM ----------
// 不用 ledcWrite：它每次要等满一个 20 ms 周期，会把运动任务和网页一起拖死
static const uint32_t PWM_HZ = 3200000;   // 每格 0.3125 微秒
static mcpwm_cmpr_handle_t cmp_[3];
static mcpwm_gen_handle_t gen_[3];
static volatile int64_t zero_ = 0;   // 这一周期开始的时刻，微秒
static bool IRAM_ATTR onZero(mcpwm_timer_handle_t, const mcpwm_timer_event_data_t *, void *) { zero_ = esp_timer_get_time(); return false; }

static void servoBegin() {
  mcpwm_timer_handle_t timer;
  mcpwm_timer_config_t tc = {};
  tc.group_id = 0;
  tc.clk_src = MCPWM_TIMER_CLK_SRC_DEFAULT;
  tc.resolution_hz = PWM_HZ;
  tc.period_ticks = PWM_HZ / 50;
  tc.count_mode = MCPWM_TIMER_COUNT_MODE_UP;
  ESP_ERROR_CHECK(mcpwm_new_timer(&tc, &timer));
  for (int i = 0; i < 3; i++) {
    mcpwm_oper_handle_t op;
    mcpwm_operator_config_t oc = {};
    oc.group_id = 0;
    ESP_ERROR_CHECK(mcpwm_new_operator(&oc, &op));
    ESP_ERROR_CHECK(mcpwm_operator_connect_timer(op, timer));
    mcpwm_comparator_config_t cc = {};
    cc.flags.update_cmp_on_tez = true;   // 新角度从下一个周期开始，脉冲不会断在中间
    ESP_ERROR_CHECK(mcpwm_new_comparator(op, &cc, &cmp_[i]));
    mcpwm_generator_config_t gc = {};
    gc.gen_gpio_num = PINS[i];
    ESP_ERROR_CHECK(mcpwm_new_generator(op, &gc, &gen_[i]));
    ESP_ERROR_CHECK(mcpwm_generator_set_force_level(gen_[i], 0, true));   // 先不给信号
    ESP_ERROR_CHECK(mcpwm_comparator_set_compare_value(cmp_[i], PWM_HZ / 1000000.0f * 1500));
    ESP_ERROR_CHECK(mcpwm_generator_set_action_on_timer_event(gen_[i], MCPWM_GEN_TIMER_EVENT_ACTION(MCPWM_TIMER_DIRECTION_UP, MCPWM_TIMER_EVENT_EMPTY, MCPWM_GEN_ACTION_HIGH)));
    ESP_ERROR_CHECK(mcpwm_generator_set_action_on_compare_event(gen_[i], MCPWM_GEN_COMPARE_EVENT_ACTION(MCPWM_TIMER_DIRECTION_UP, cmp_[i], MCPWM_GEN_ACTION_LOW)));
  }
  mcpwm_timer_event_callbacks_t cb = {};
  cb.on_empty = onZero;
  ESP_ERROR_CHECK(mcpwm_timer_register_event_callbacks(timer, &cb, nullptr));
  ESP_ERROR_CHECK(mcpwm_timer_enable(timer));
  ESP_ERROR_CHECK(mcpwm_timer_start_stop(timer, MCPWM_TIMER_START_NO_STOP));
}
static volatile bool dry = false;      // 空跑：走流程但不给舵机信号，查问题用
static volatile uint32_t ticks = 0, late = 0;
static void servoWrite(int i, float us) {   // us = 0 表示不给信号
  static bool on[3];
  if (dry) us = 0;
  if (us > 0) mcpwm_comparator_set_compare_value(cmp_[i], (uint32_t)(us * (PWM_HZ / 1000000.0f) + 0.5f));
  if ((us > 0) != on[i]) {
    // 脉冲最长 2.5 ms。等它发完再开关，切在半截舵机会抽一下
    for (int n = 0; n < 5; n++) {
      int64_t t = (esp_timer_get_time() - zero_) % 20000;
      if (t > 2700 && t < 19000) break;
      vTaskDelay(1);
    }
    on[i] = us > 0;
    mcpwm_generator_set_force_level(gen_[i], on[i] ? -1 : 0, true);
  }
}

// 运动放在单独的任务里，网页再忙也不会让笔停顿
// 断电记录：电压掉太低重启时，这块内存还在；整个断电就没了
struct Box { uint32_t magic; float us[3]; uint32_t st, ph, up; };
RTC_NOINIT_ATTR static Box box;
static const uint32_t BOX_OK = 0x46424258;
struct Boot { uint8_t why, st, ph, drawing; uint32_t up; };   // drawing = 断电时正在画图
struct Boots { uint32_t n; Boot b[10]; };                      // [0] 最近
static Boots boots = {};

static void motionTask(void *) {
  TickType_t t = xTaskGetTickCount();
  for (;;) {
    float us[3];
    {
      Guard g;
      plotter.tick(0.02f);
      for (int i = 0; i < 3; i++) us[i] = plotter.out(i);
      for (int i = 0; i < 3; i++) box.us[i] = plotter.us[i];
      box.st = plotter.st; box.ph = plotter.ph; box.up = millis() / 1000; box.magic = plotter.st == fb::OFF ? 0 : BOX_OK;
    }
    for (int i = 0; i < 3; i++) servoWrite(i, us[i]);
    ticks = ticks + 1;
    if (xTaskGetTickCount() - t > pdMS_TO_TICKS(25)) { t = xTaskGetTickCount(); late = late + 1; }   // 被打断过：不赶进度，免得突然加速
    vTaskDelayUntil(&t, pdMS_TO_TICKS(20));
  }
}

// ---------- 图案存在闪存里，把内存留给 Wi-Fi 和蓝牙 ----------
static const esp_partition_t *part_;
static bool storePoint(int i, fb::Pt p) {
  if (i % 1024 == 0 && esp_partition_erase_range(part_, i * 4, 4096) != ESP_OK) return false;   // 每 4 KB 擦一次
  return esp_partition_write(part_, i * 4, &p, sizeof p) == ESP_OK;
}
static bool storeBegin() {
  part_ = esp_partition_find_first(ESP_PARTITION_TYPE_DATA, ESP_PARTITION_SUBTYPE_DATA_SPIFFS, nullptr);
  const void *m;
  esp_partition_mmap_handle_t h;
  if (!part_ || part_->size < 65536 || esp_partition_mmap(part_, 0, 65536, ESP_PARTITION_MMAP_DATA, &m, &h) != ESP_OK) return false;
  plotter.pts = (const fb::Pt *)m;
  plotter.store = storePoint;
  return true;
}

// ---------- 网页：能同时接多条连接，手机开的空连接不会卡住别人 ----------
static std::string body_;   // 由 cmdLock_ 保护，网页和蓝牙轮流用
static SemaphoreHandle_t cmdLock_;
static bool plain_;

static std::string argOf(const char *k) {
  if (plain_) return strcmp(k, "plain") ? "" : body_;
  size_t i = 0, n = strlen(k);
  while (i < body_.size()) {
    size_t e = body_.find('&', i);
    if (e == std::string::npos) e = body_.size();
    if (e - i > n && body_.compare(i, n, k) == 0 && body_[i + n] == '=') return body_.substr(i + n + 1, e - i - n - 1);
    i = e + 1;
  }
  return "";
}

// 状态里带上开机时间，网页能看出板子有没有重启过。调用时要拿着 lock_
static std::string stateNow() {
  std::string s = fb::stateJson(plotter, note);
  return s.insert(1, "\"up\":" + std::to_string(millis() / 1000) + ",");
}

// ---------- 校准记录：最近 5 份，[0] 最新，断电和恢复出厂设置都不会丢 ----------
struct Cal { uint32_t t; float center[3], k[3], slack[2]; };   // t = 1970 年起的秒数，0 = 不知道时间
struct Hist { uint32_t n; Cal c[5]; };
static Hist hist = {};

static void remember(uint32_t t) {   // 调用时要拿着 lock_
  Cal c;
  c.t = t;
  memcpy(c.center, plotter.cfg.center, sizeof c.center);
  memcpy(c.k, plotter.cfg.k, sizeof c.k);
  memcpy(c.slack, plotter.cfg.slack, sizeof c.slack);
  fb::Config def;
  if (!memcmp(c.center, def.center, sizeof c.center) && !memcmp(c.k, def.k, sizeof c.k)) return;   // 出厂值不用记
  uint32_t i = 0;
  while (i < hist.n && memcmp(hist.c[i].center, c.center, sizeof c - sizeof c.t)) i++;
  if (i < hist.n && hist.c[i].t) c.t = hist.c[i].t;   // 已经有同样的一份：挪到最前面，时间不变
  if (i == hist.n) { if (hist.n < 5) hist.n++; else i = 4; }
  for (; i > 0; i--) hist.c[i] = hist.c[i - 1];
  hist.c[0] = c;
  prefs.putBytes("hist", &hist, sizeof hist);
}
static std::string calsJson() {
  Guard g;
  std::string s = "[";
  char b[60];
  for (uint32_t i = 0; i < hist.n; i++) {
    bool same = !memcmp(hist.c[i].center, plotter.cfg.center, 12) && !memcmp(hist.c[i].k, plotter.cfg.k, 12) && !memcmp(hist.c[i].slack, plotter.cfg.slack, 8);
    snprintf(b, sizeof b, "%s{\"t\":%u,\"now\":%d}", i ? "," : "", (unsigned)hist.c[i].t, same);
    s += b;
  }
  return s + "]";
}

// 网页和蓝牙共用的命令入口
static fb::Reply runCommand(const char *uri, std::string &body, bool plain) {
  xSemaphoreTake(cmdLock_, portMAX_DELAY);
  body_.swap(body);
  plain_ = plain;
  fb::Reply r;
  fb::Config save;
  bool dirty;
  {
    Guard g;
    uint32_t t = strtoul(argOf("t").c_str(), nullptr, 10);
    if (!strcmp(uri, "/api/recal")) {
      std::string v = argOf("i");
      uint32_t i = v.empty() ? 99 : atoi(v.c_str());
      if (i < hist.n) {
        Cal c = hist.c[i];
        bool ok = plotter.setCal(c.center, c.k, c.slack);
        r = {ok ? 200 : 409, std::string("{\"ok\":") + (ok ? "true" : "false") + ",\"msg\":\"" + plotter.msg + "\"}"};
      } else r = {409, "{\"ok\":false,\"msg\":\"没有这份记录\"}"};
    } else {
      // 重新校准、恢复出厂、改虚位之前，先把现在这份存下来
      if (!strcmp(uri, "/api/reset") || (!strcmp(uri, "/api/enable") && argOf("assembly") == "1")) remember(t);
      r = fb::command(plotter, uri, argOf);
      if (r.code == 200 && !strcmp(uri, "/api/home")) remember(t);   // 校准完成
    }
    dirty = plotter.cfgDirty;
    plotter.cfgDirty = false;
    save = plotter.cfg;
  }
  if (dirty) prefs.putBytes("cfg", &save, sizeof save);
  if (r.code == 200 && !strcmp(uri, "/api/home")) prefs.putBool("asm", false);   // 校准完成，以后通电不再自动转
  xSemaphoreGive(cmdLock_);
  return r;
}

static esp_err_t sendJson(httpd_req_t *q, int code, const std::string &s) {
  httpd_resp_set_status(q, code == 200 ? "200 OK" : code == 409 ? "409 Conflict" : code == 413 ? "413 Payload Too Large" : "400 Bad Request");
  httpd_resp_set_type(q, "application/json");
  httpd_resp_set_hdr(q, "Cache-Control", "no-store");
  return httpd_resp_send(q, s.data(), s.size());
}

static esp_err_t onGet(httpd_req_t *q) {
  if (!strcmp(q->uri, "/api/state")) {
    std::string s;
    { Guard g; s = stateNow(); }
    return sendJson(q, 200, s);
  }
  if (!strncmp(q->uri, "/hz.bin", 7)) {   // 汉字笔画，约 1 MB，一块一块发
    httpd_resp_set_type(q, "application/octet-stream");
    httpd_resp_set_hdr(q, "Content-Encoding", "gzip");
    httpd_resp_set_hdr(q, "Cache-Control", "max-age=31536000, immutable");
    for (size_t i = 0; i < HZ_LEN; i += 4096)
      if (httpd_resp_send_chunk(q, (const char *)HZ + i, min((size_t)4096, HZ_LEN - i)) != ESP_OK) return ESP_FAIL;
    return httpd_resp_send_chunk(q, nullptr, 0);
  }
  if (!strcmp(q->uri, "/api/cals")) return sendJson(q, 200, calsJson());
  if (!strcmp(q->uri, "/") || !strncmp(q->uri, "/?", 2)) {
    Serial.println("网页：有设备打开了控制页面");
    httpd_resp_set_type(q, "text/html; charset=utf-8");
    httpd_resp_set_hdr(q, "Cache-Control", "no-store");
    return httpd_resp_send(q, WEB_PAGE, sizeof WEB_PAGE - 1);
  }
  // 手机检查能不能上网时，转到控制页面，手机就会自动弹出来
  httpd_resp_set_status(q, "302 Found");
  httpd_resp_set_hdr(q, "Location", "http://192.168.4.1/");
  httpd_resp_set_hdr(q, "Cache-Control", "no-store");
  return httpd_resp_send(q, nullptr, 0);
}

static esp_err_t onPost(httpd_req_t *q) {
  if (q->content_len > 16384) return sendJson(q, 413, "{\"ok\":false,\"msg\":\"一次发的内容太多\"}");
  std::string body(q->content_len, 0);
  size_t got = 0;
  int late = 0;
  while (got < body.size()) {
    int n = httpd_req_recv(q, &body[got], body.size() - got);
    if (n == HTTPD_SOCK_ERR_TIMEOUT && ++late < 2) continue;
    if (n <= 0) return ESP_FAIL;
    got += n;
  }
  char type[40] = "";
  httpd_req_get_hdr_value_str(q, "Content-Type", type, sizeof type);
  fb::Reply r = runCommand(q->uri, body, !strncmp(type, "text/plain", 10));
  return sendJson(q, r.code, r.body);
}

static bool webBegin() {
  httpd_config_t c = HTTPD_DEFAULT_CONFIG();
  c.stack_size = 10240;
  c.lru_purge_enable = true;   // 连接满了就关掉最久没用的
  c.uri_match_fn = httpd_uri_match_wildcard;
  c.core_id = 0;
  c.max_open_sockets = 5;
  httpd_handle_t h = nullptr;
  if (httpd_start(&h, &c) != ESP_OK) return false;
  httpd_uri_t get = {}, post = {};
  get.uri = "/*"; get.method = HTTP_GET; get.handler = onGet;
  post.uri = "/api/*"; post.method = HTTP_POST; post.handler = onPost;
  return httpd_register_uri_handler(h, &get) == ESP_OK && httpd_register_uri_handler(h, &post) == ESP_OK;
}

void setup() {
  // 上电先不给舵机信号，等网页上点“启用舵机”才动
  servoBegin();
  Serial.begin(115200);
  lock_ = xSemaphoreCreateMutex();
  cmdLock_ = xSemaphoreCreateMutex();

  if (esp_reset_reason() == ESP_RST_BROWNOUT) note = "上次因为供电不足重启了。换 5V 2A 以上的充电头，或给舵机单独供电";

  if (!storeBegin()) Serial.println("闪存空间打不开");

  prefs.begin("fivebar", false);
  fb::Config c;
  // 记下这次为什么重启、断电时在做什么
  if (prefs.getBytesLength("boots") == sizeof boots) prefs.getBytes("boots", &boots, sizeof boots);
  if (boots.n > 10) boots = {};
  {
    int why = esp_reset_reason();
    bool drawing = prefs.getBool("run", false), have = why != ESP_RST_POWERON && box.magic == BOX_OK;
    memmove(boots.b + 1, boots.b, sizeof boots.b - sizeof boots.b[0]);
    boots.b[0] = {(uint8_t)why, (uint8_t)(have ? box.st : 255), (uint8_t)(have ? box.ph : 255), drawing, have ? box.up : 0};
    if (boots.n < 10) boots.n++;
    prefs.putBytes("boots", &boots, sizeof boots);
    if (drawing) {
      prefs.putBool("run", false);
      if (!*note) note = why == ESP_RST_POWERON ? "上次画到一半断电了。如果不是你拔的线，就是充电头或线供电不够" : "上次画到一半，板子自己重启了，多半是电压突然掉低。换 5V 2A 以上的充电头和短一点的线";
    }
    if (have) plotter.restore(box.us);
    box.magic = 0;
  }

  size_t len = prefs.getBytesLength("cfg");   // 旧版少最后一个数（彻底抬笔），也要能读
  if ((len == sizeof c || len == sizeof c - sizeof c.camTop) && prefs.getBytes("cfg", &c, sizeof c) == len) {
    if (len < sizeof c) c.camTop = max(105.0f, c.camUp);
    if (c.ok()) plotter.cfg = c;
  }
  if (!prefs.getBool("slow", false)) {   // 只做一次：把以前存的速度放慢
    plotter.cfg.travel = min(plotter.cfg.travel, 35.0f);
    plotter.cfg.accel = min(plotter.cfg.accel, 40.0f);
    prefs.putBytes("cfg", &plotter.cfg, sizeof plotter.cfg);
    prefs.putBool("slow", true);
  }

  if (prefs.getBytesLength("hist") == sizeof hist) prefs.getBytes("hist", &hist, sizeof hist);
  if (hist.n > 5) hist = {};
  if (!hist.n) remember(0);   // 第一次开机，先把现在的校准存一份

  // 供电不足重启后不自动转，免得反复重启
  autoAsm = prefs.getBool("asm", false) && esp_reset_reason() != ESP_RST_BROWNOUT;

  WiFi.mode(WIFI_AP);
  bool ap = WiFi.softAP(AP_SSID, AP_PASS);
  Serial.printf("\n热点 %s：%s  网址 http://%s/\n", ap ? "已开" : "失败", AP_SSID, WiFi.softAPIP().toString().c_str());

  WiFi.setTxPower(WIFI_POWER_8_5dBm);   // 就在桌上用，发射功率调低，省电
  WiFi.onEvent([](arduino_event_id_t e, arduino_event_info_t) {
    if (e == ARDUINO_EVENT_WIFI_AP_STACONNECTED) Serial.println("Wi-Fi：有设备连上了");
    if (e == ARDUINO_EVENT_WIFI_AP_STAIPASSIGNED) Serial.println("Wi-Fi：已分到地址");
    if (e == ARDUINO_EVENT_WIFI_AP_STADISCONNECTED) Serial.println("Wi-Fi：有设备断开了");
  });
  dns.start(53, "*", WiFi.softAPIP());
  Serial.println(webBegin() ? "网页服务已开" : "网页服务启动失败");

  bt::begin(AP_SSID);
  Serial.printf("蓝牙已开，剩余内存 %u 字节\n", (unsigned)ESP.getFreeHeap());

  xTaskCreatePinnedToCore(motionTask, "motion", 8192, nullptr, 5, nullptr, 1);
}

// 电脑用 USB 线发的指令：asm = 进入安装模式，off = 断开舵机信号，state = 看状态
// keep = 以后一通电就进安装模式，nokeep = 取消
// fit 左中心 左比例 左虚位 右中心 右比例 右虚位 = 写入照片算出的补偿
static void usbCommand() {
  static String line;
  while (Serial.available()) {
    char ch = Serial.read();
    if (ch != '\n') { if (line.length() < 90) line += ch; continue; }
    line.trim();
    std::string s;
    fb::Config save;
    bool dirty;
    {
      Guard g;
      if (line == "asm") plotter.enable(true);
      else if (line == "off") plotter.estop();
      else if (line == "keep") prefs.putBool("asm", true);
      else if (line == "nokeep") prefs.putBool("asm", false);
      float f[6];
      if (sscanf(line.c_str(), "fit %f %f %f %f %f %f", f, f + 1, f + 2, f + 3, f + 4, f + 5) == 6)
        Serial.println(plotter.setFit(f) ? "补偿已写入" : "补偿没写入");
      s = stateNow();
      dirty = plotter.cfgDirty;
      plotter.cfgDirty = false;
      save = plotter.cfg;
    }
    if (dirty) prefs.putBytes("cfg", &save, sizeof save);
    if (line == "test") {   // 存满一份图案再读回来，不动舵机
      std::string b = "t=1";
      bool ok = runCommand("/api/begin", b, false).code == 200;
      uint32_t t0 = millis(), worst = 0;
      auto X = [](int i) { return i * 7 % 401 - 200; };
      auto U = [](int i) { return 1100 + i * 3 % 301; };
      for (int i = 0; ok && i < fb::MAX_PTS;) {
        b.clear();
        for (int k = 0; k < 200 && i < fb::MAX_PTS; k++, i++) { char w[24]; snprintf(w, sizeof w, "%c %d %d ", i % 50 ? 'L' : 'M', X(i), U(i)); b += w; }
        uint32_t t1 = millis();
        ok = runCommand("/api/add", b, true).code == 200;
        worst = max(worst, (uint32_t)(millis() - t1));
      }
      int bad = 0;
      for (int i = 0; i < plotter.n; i++) if (plotter.pts[i].x != X(i) || plotter.pts[i].u != U(i) + (i % 50 ? 0 : fb::PEN_START)) bad++;
      Serial.printf("图案测试：%s，存了 %d 个点，读错 %d 个，共 %u ms，最慢一包 %u ms\n", ok ? "通过" : plotter.msg, plotter.n, bad, (unsigned)(millis() - t0), (unsigned)worst);
      b = "t=1";
      runCommand("/api/begin", b, false);
    }
    if (line == "dry" || line == "wet") {
      { Guard g; plotter.estop(); }
      dry = line == "dry";
      Serial.println(dry ? "空跑：开" : "空跑：关");
    }
    if (line == "on" && dry) { std::string b = "t=1"; Serial.printf("空跑启用：%d\n", runCommand("/api/enable", b, false).code); }
    if (line == "boots") for (uint32_t i = 0; i < boots.n; i++) { const Boot &b = boots.b[i]; Serial.printf("重启%u：原因 %d，画图中 %d，状态 %d，阶段 %d，运行了 %u 秒\n", (unsigned)i, b.why, b.drawing, b.st, b.ph, (unsigned)b.up); }
    if (line == "dryjob" && dry) {   // 空跑画两笔，舵机不通信号
      std::string b = "t=1";
      runCommand("/api/begin", b, false);
      b = "M -200 1000 L 200 1000 M 200 1200 L -200 1200";
      runCommand("/api/add", b, true);
      b = "t=1";
      Serial.printf("空跑画图：%d\n", runCommand("/api/start", b, false).code);
    }
    if (line == "out") { Guard g; Serial.printf("输出 %.0f %.0f %.0f\n", plotter.out(0), plotter.out(1), plotter.out(2)); }
    if (line == "camcal" && dry) { std::string b = "t=1"; runCommand("/api/camcal", b, false); }
    if (line == "mem") Serial.printf("开机 %lu 秒，运动 %lu 次，被打断 %lu 次，重启原因 %d\n", millis() / 1000, (unsigned long)ticks, (unsigned long)late, (int)esp_reset_reason());
    if (line == "mem") Serial.printf("内存：剩 %u，最少到过 %u，最大块 %u，loop 栈剩 %u\n", (unsigned)ESP.getFreeHeap(), (unsigned)ESP.getMinFreeHeap(), (unsigned)ESP.getMaxAllocHeap(), (unsigned)uxTaskGetStackHighWaterMark(nullptr));
    line = "";
    Serial.println(s.c_str());
  }
}

static std::string btHandle(char type, const std::string &path, std::string body) {
  if (type == 'G' && path == "/api/cals") return "200\n" + calsJson();
  if (type == 'G') { Guard g; return "200\n" + stateNow(); }
  fb::Reply r = runCommand(path.c_str(), body, type == 'P');
  return std::to_string(r.code) + "\n" + r.body;
}

// 没人连时 Wi-Fi 和蓝牙都开着；一边连上就关掉另一边，断开后再都打开
static void switchLinks() {
  static bool wifi = true;
  if (wifi && bt::linked && bt::authed) {
    esp_wifi_stop();
    wifi = false;
    Serial.println("Wi-Fi：关闭（蓝牙在用）");
  } else if (!wifi && !bt::linked) {
    esp_wifi_start();
    WiFi.setTxPower(WIFI_POWER_8_5dBm);
    wifi = true;
    Serial.println("Wi-Fi：打开");
  }
  static uint32_t last = 0;
  if (wifi && millis() - last > 300) {
    last = millis();
    wifi_sta_list_t l = {};
    bt::allow(!(esp_wifi_ap_get_sta_list(&l) == ESP_OK && l.num > 0));
  }
}

void loop() {
  static int shown = -1;
  if (plotter.st != shown) {
    static const char *N[] = {"关", "启动中", "准备好", "画图", "暂停", "移动", "校准"};
    bool was = shown == fb::JOB || shown == fb::PAUSED, now = plotter.st == fb::JOB || plotter.st == fb::PAUSED;
    shown = plotter.st;
    if (was != now) { prefs.putBool("run", now); if (now) { Guard g; note = ""; } }
    Serial.printf("[%lu] 舵机状态：%s\n", millis(), N[shown]);
  }
  usbCommand();
  bt::poll(AP_PASS, btHandle);
  switchLinks();
  if (autoAsm && millis() > 4000) {
    autoAsm = false;
    Guard g;
    plotter.enable(true);
    Serial.println("自动进入安装模式");
  }
  delay(5);
}
