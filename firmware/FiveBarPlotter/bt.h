// 蓝牙（BLE）连接，给 Mac 上的 Chrome 用。和网页走同一套命令
// 一条消息 = 2 字节长度（低位在前）+ 内容，按蓝牙包大小切开发。
// 收：密码\n类型(G/F/P)+编号\n路径\n正文    发：编号 状态码\n正文
// 电脑没等到回答会用同一个编号重发；编号相同就只重发回答，不会重复执行
#pragma once
#include <BLE2902.h>
#include <BLEDevice.h>
#include <esp_mac.h>
#include <string>

#define BT_SERVICE "6f1d0001-5a3c-4b8e-9d27-3c1e5a7b9f10"
#define BT_RX      "6f1d0002-5a3c-4b8e-9d27-3c1e5a7b9f10"
#define BT_TX      "6f1d0003-5a3c-4b8e-9d27-3c1e5a7b9f10"

namespace bt {
static BLEServer *server;
static BLECharacteristic *tx;
static SemaphoreHandle_t mu;
static std::string in, ready, lastId, lastReply;
static uint32_t lastRx = 0;
static bool has = false;
static volatile bool gone = false, linked = false;
static bool authed = false, adv = false;   // authed：密码对上了，才算真正连上
static uint32_t since = 0;

struct Conn : BLEServerCallbacks {
  void onConnect(BLEServer *) override { linked = true; adv = false; since = millis(); Serial.println("蓝牙：有设备连上了"); }
  void onDisconnect(BLEServer *) override { linked = false; gone = true; }
};
struct Rx : BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic *c) override {
    xSemaphoreTake(mu, portMAX_DELAY);
    if (millis() - lastRx > 700) in.clear();   // 上一条没收全，丢掉重来
    lastRx = millis();
    in.append((const char *)c->getData(), c->getLength());
    if (in.size() >= 2) {
      size_t n = (uint8_t)in[0] | (uint8_t)in[1] << 8;
      if (n > 8192 || in.size() > n + 2) in.clear();
      else if (in.size() == n + 2) { ready.assign(in, 2, n); in.clear(); has = true; }
    }
    xSemaphoreGive(mu);
  }
};

inline void begin(const char *name) {
  mu = xSemaphoreCreateMutex();
  // 换一个蓝牙地址：这块板子以前做过别的项目，电脑会按旧地址显示旧名字
  uint8_t mac[6];
  if (esp_read_mac(mac, ESP_MAC_BT) == ESP_OK) {
    mac[0] = (mac[0] | 0x02) & 0xFE;   // 本地自定义地址
    mac[5] ^= 0x5B;
    esp_iface_mac_addr_set(mac, ESP_MAC_BT);
  }
  BLEDevice::init(name);
  BLEDevice::setMTU(247);
  BLEDevice::setPower(ESP_PWR_LVL_N0);   // 发射功率调低，省电
  server = BLEDevice::createServer();
  server->setCallbacks(new Conn);
  BLEService *s = server->createService(BT_SERVICE);
  BLECharacteristic *rx = s->createCharacteristic(BT_RX, BLECharacteristic::PROPERTY_WRITE);
  rx->setCallbacks(new Rx);
  tx = s->createCharacteristic(BT_TX, BLECharacteristic::PROPERTY_NOTIFY);
  tx->addDescriptor(new BLE2902);
  s->start();
  BLEAdvertising *a = BLEDevice::getAdvertising();
  a->addServiceUUID(BT_SERVICE);
  a->setScanResponse(true);
  BLEDevice::startAdvertising();
  adv = true;
}

// Wi-Fi 有人用时关掉蓝牙，没人用时再打开
inline void allow(bool on) {
  if (!on && linked && !authed) server->disconnect(server->getConnId());
  if (linked || on == adv) return;
  if (on) BLEDevice::startAdvertising(); else BLEDevice::stopAdvertising();
  adv = on;
  Serial.println(on ? "蓝牙：打开" : "蓝牙：关闭（Wi-Fi 在用）");
}

// 在 loop 里调用；handle(类型, 路径, 正文) 返回要回的内容
template <class H> void poll(const char *pass, H handle) {
  if (gone) {
    gone = false;
    authed = false;
    adv = false;
    lastId.clear();
    xSemaphoreTake(mu, portMAX_DELAY); in.clear(); has = false; xSemaphoreGive(mu);
    Serial.println("蓝牙：设备断开了");
  }
  if (linked && !authed && millis() - since > 15000) { since = millis(); server->disconnect(server->getConnId()); }   // 连上却不报密码的，断开
  if (!has) return;
  std::string m;
  xSemaphoreTake(mu, portMAX_DELAY); m.swap(ready); has = false; xSemaphoreGive(mu);
  size_t a = m.find('\n'), b = a == std::string::npos ? a : m.find('\n', a + 1), c = b == std::string::npos ? b : m.find('\n', b + 1);
  std::string r;
  if (c == std::string::npos) r = "0 400\n{\"ok\":false,\"msg\":\"命令不对\"}";
  else if (m.compare(0, a, pass)) r = "0 403\n{\"ok\":false,\"msg\":\"密码不对\"}";
  else {
    authed = true;
    std::string id = m.substr(a + 2, b - a - 2), path = m.substr(b + 1, c - b - 1);
    if (id == lastId) { r = lastReply; Serial.printf("蓝牙：重发 %s\n", path.c_str()); }
    else {
      uint32_t t = millis();
      r = id + " " + handle(m[a + 1], path, m.substr(c + 1));
      lastId = id; lastReply = r;
      if (m[a + 1] != 'G') Serial.printf("[%lu] 蓝牙命令 %s，用了 %lu ms\n", millis(), path.c_str(), millis() - t);
    }
  }
  std::string o;
  o += (char)(r.size() & 255); o += (char)(r.size() >> 8); o += r;
  size_t step = 20, mtu = server->getPeerMTU(server->getConnId());
  if (mtu > 23) step = mtu - 3;
  if (step > 180) step = 180;
  for (size_t i = 0; i < o.size() && !gone; i += step) {
    tx->setValue((uint8_t *)&o[i], o.size() - i < step ? o.size() - i : step);
    tx->notify();
    delay(8);
  }
}
}  // namespace bt
