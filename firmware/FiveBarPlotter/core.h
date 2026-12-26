// 运动控制核心：不依赖 Arduino，电脑上也能编译测试
#pragma once
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include "config.h"

namespace fb {
constexpr float DEG = 57.29577951f;
constexpr float A_MIN = -12, A_MAX = 131;      // 主动臂角度范围：0 = 指向正前方，向外为正
constexpr float CAM_MIN = -40, CAM_MAX = 130;  // 凸轮角度范围：0 = 装笔位置，105 = 最高；放宽一点，落笔抬笔由用户自己定
constexpr float US_MIN = 500, US_MAX = 2500;
constexpr float HOME_X = 0, HOME_U = 122;
constexpr int MAX_PTS = 12000;
enum { L = 0, R = 1, C = 2 };
// 舵机转到正中时，各轴应该在的角度
constexpr float MID[3] = {60, 60, 45};

inline float clampf(float v, float a, float b) { return v < a ? a : v > b ? b : v; }

struct Config {
  uint32_t magic = 0x46423032;
  float center[3] = {1500, 1500, 1500};   // 轴在 MID 角度时的脉宽（us）
  float k[3] = {10.5f, -10.5f, 10.5f};    // 每度多少 us，负数 = 反向
  float penD = 10;                        // 笔杆直径
  float speed = 25, travel = 35, accel = 40;
  float camUp = 105, camDown = -10;       // 写字抬笔（笔画之间）、写字落笔。落笔比装笔位置再低一点，让笔靠平台自重压纸
  float slack[2] = {0, 0};                // 齿轮虚位补偿（度）
  float camTop = 105;                     // 彻底抬笔；必须放在最后，旧版存的设置里没有它
  bool ok() const {
    if (magic != 0x46423032) return false;
    for (int i = 0; i < 3; i++)
      if (!(center[i] >= 700 && center[i] <= 2300) || !(fabsf(k[i]) >= 6 && fabsf(k[i]) <= 15)) return false;
    return penD >= 7 && penD <= 12 && speed >= 2 && speed <= 80 && travel >= 5 && travel <= 120 && accel >= 20 && accel <= 600 &&
           camTop <= CAM_MAX && camTop >= camUp && camDown >= CAM_MIN && camUp - camDown >= 5 && slack[0] >= 0 && slack[0] <= 5 && slack[1] >= 0 && slack[1] <= 5;
  }
};

struct Angles { float a[2]; bool ok; };

inline bool inArea(float x, float u, float m = 0.06f) {
  return x >= -AREA_X - m && x <= AREA_X + m && u >= AREA_U0 - m && u <= AREA_U1 + m;
}

// 转轴中心 E -> 两个主动臂角度（度）
inline Angles ikPivot(float x, float u) {
  Angles r{{0, 0}, false};
  for (int i = 0; i < 2; i++) {
    float s = i ? 1.f : -1.f, dx = s * (x - s * ARM_SPAN / 2), q = dx * dx + u * u, d = sqrtf(q);
    float c = (ARM_DRIVE * ARM_DRIVE + q - ARM_ROD * ARM_ROD) / (2 * ARM_DRIVE * d);
    if (!(fabsf(c) <= 1)) return r;
    r.a[i] = (atan2f(dx, u) + acosf(c)) * DEG;
    if (r.a[i] < A_MIN || r.a[i] > A_MAX) return r;
  }
  r.ok = true;
  return r;
}

inline void elbow(int i, float aDeg, float &x, float &u) {
  float s = i ? 1.f : -1.f, a = aDeg / DEG;
  x = s * (ARM_SPAN / 2 + ARM_DRIVE * sinf(a));
  u = ARM_DRIVE * cosf(a);
}

// 笔不是正好 10 mm 时，笔尖相对转轴中心的偏移（方向垂直于左从动臂）
inline void penOffset(float aL, float ex, float eu, float penD, float &ox, float &ou) {
  float cx, cu;
  elbow(L, aL, cx, cu);
  float dx = ex - cx, dy = cu - eu, n = sqrtf(dx * dx + dy * dy), o = (PEN_REF_D - penD) * 0.70710678f;
  ox = -o * dy / n;
  ou = -o * dx / n;
}

// 笔尖 -> 主动臂角度
inline Angles ik(float x, float u, float penD) {
  float ex = x, eu = u;
  Angles r = ikPivot(ex, eu);
  for (int i = 0; i < 6 && r.ok && fabsf(penD - PEN_REF_D) > 0.01f; i++) {
    float ox, ou;
    penOffset(r.a[L], ex, eu, penD, ox, ou);
    ex = x - ox; eu = u - ou;
    r = ikPivot(ex, eu);
  }
  return r;
}

// 主动臂角度 -> 笔尖
inline bool fk(float aL, float aR, float penD, float &x, float &u) {
  float cx, cu, dx, du;
  elbow(L, aL, cx, cu); elbow(R, aR, dx, du);
  float vx = dx - cx, vu = du - cu, h = sqrtf(vx * vx + vu * vu), q = ARM_ROD * ARM_ROD - h * h / 4;
  if (h < 1 || q < 0) return false;
  float t = sqrtf(q) / h, ex = (cx + dx) / 2 - vu * t, eu = (cu + du) / 2 + vx * t, ox, ou;
  penOffset(aL, ex, eu, penD, ox, ou);
  x = ex + ox; u = eu + ou;
  return true;
}

struct Pt { int16_t x, u; };              // 0.1 mm；u 加 PEN_START 表示新的一笔
constexpr int16_t PEN_START = 8192;

enum State : uint8_t { OFF, STARTING, IDLE, JOB, PAUSED, MOVE, SERVO };
enum Phase : uint8_t { P_LIFT, P_TRAVEL, P_LOWER, P_DRAW, P_HOME_LIFT, P_HOME, P_SETTLE, P_RUNIN };

class Plotter {
 public:
  Config cfg;
  State st = OFF;
  Phase ph = P_LIFT;
  float x = HOME_X, u = HOME_U, cam = 105, v = 0;
  float us[3] = {1500, 1500, 1500};       // 正在输出的脉宽
  bool active[3] = {false, false, false}; // 有没有给舵机信号
  bool cfgDirty = false;                  // 主程序看到后保存到闪存
  bool pausing = false, stopping = false, hasJob = false;
  int n = 0, idx = 0;
  float total = 0, done = 0;
  const char *msg = "";
  int solo = 0;                           // 只校准凸轮：0 = 没有；1 = 进行中，加 2 = 定了写字落笔，加 4 = 写字抬笔，加 8 = 彻底抬笔
  const Pt *pts = nullptr;                // 图案的点，存在闪存里，由主程序提供
  bool (*store)(int, Pt) = nullptr;       // 写入第 i 个点，从 0 开始按顺序写

  bool isStart(int i) const { return pts[i].u >= PEN_START; }
  float px(int i) const { return pts[i].x * 0.1f; }
  float pu(int i) const { return (pts[i].u - (isStart(i) ? PEN_START : 0)) * 0.1f; }
  float angleOf(int i) const { return MID[i] + (us[i] - cfg.center[i]) / cfg.k[i]; }
  float usFor(int i, float a) const { return clampf(cfg.center[i] + (a - MID[i]) * cfg.k[i], US_MIN, US_MAX); }

  bool homing() const { return ph == P_HOME_LIFT || ph == P_HOME; }

  // ---------- 命令 ----------
  bool enable(bool assembly) {
    if (st != OFF) return fail("舵机已经启用");
    assembly_ = assembly; solo = 0;
    if (assembly) for (bool &h : calHas) h = false;   // 舵盘可能重装过，旧的记录不能接着用
    float was[3] = {us[0], us[1], us[2]};
    x = HOME_X; u = HOME_U; cam = cfg.camTop; v = 0; timer = 0; camV = 0; for (float &q : usV) q = 0; lastA[0] = lastA[1] = NAN; slackNow[0] = slackNow[1] = 0;
    if (assembly) for (int i = 0; i < 3; i++) us[i] = cfg.center[i];
    else outputs(0);
    for (int i = 0; i < 3; i++) {
      tgt[i] = us[i];
      if (known && !assembly) us[i] = was[i];   // 从断开时的位置慢慢过去，不猛跳
    }
    st = STARTING;
    return good();
  }
  // 只校准凸轮：左右臂停住不动，它们的校准也不会改
  bool camCal() {
    if (st == OFF) { enable(false); assembly_ = true; }
    else if (st == IDLE) { for (int i = 0; i < 3; i++) tgt[i] = us[i]; st = SERVO; }
    else return fail("先停下来再校准凸轮");
    solo = 1;
    return good();
  }
  // 把凸轮现在的位置定为落笔或抬笔
  bool camSet(int which) {   // 0 = 写字落笔，1 = 写字抬笔，2 = 彻底抬笔
    if (st != SERVO || !solo) return fail("先点“开始校准凸轮”");
    if (fabsf(us[C] - tgt[C]) > 0.5f) return fail("等舵机停下再点");
    Config c = cfg;
    float a = angleOf(C);
    if (which == 0) c.camDown = a;
    else if (which == 1) { c.camUp = a; if (c.camTop < a) c.camTop = a; }
    else c.camTop = a;
    if (c.camTop < c.camUp) return fail("彻底抬笔不能比写字抬笔低");
    if (c.camUp - c.camDown < 5) return fail("写字抬笔要比落笔至少高 5°");
    if (!c.ok()) return fail("转过头了，往回一点");
    cfg = c; cfgDirty = true; solo |= 2 << which;
    msg = which == 0 ? "写字落笔已保存" : which == 1 ? "写字抬笔已保存" : "彻底抬笔已保存";
    return true;
  }
  // 要输出的脉宽，0 = 不给信号。凸轮停稳后松劲，不然舵机一直顶着机头的重量，会嗡嗡响
  float out(int i) const { return active[i] && !(i == C && still > 1.5f) ? us[i] : 0; }
  // 电压掉太低重启后，舵机还停在原来的地方，下次启用从那里慢慢走
  void restore(const float *w) {
    for (int i = 0; i < 3; i++) if (!(w[i] >= US_MIN && w[i] <= US_MAX)) return;
    for (int i = 0; i < 3; i++) us[i] = w[i];
    known = true;
  }
  bool estop() {   // 立刻断开舵机信号
    for (bool &a : active) a = false;
    st = OFF; solo = 0; v = 0; pausing = stopping = false;
    return good();
  }
  bool begin() {
    if (st == JOB || st == PAUSED) return fail("正在画，先停止");
    n = 0; total = 0; hasJob = false;
    return good();
  }
  // 文本格式：M x u 起笔，L x u 连线，单位 0.1 mm
  bool add(const char *s) {
    if (st == JOB || st == PAUSED) return fail("正在画，先停止");
    hasJob = false;
    while (*s) {
      while (*s == ' ' || *s == '\n' || *s == '\r') s++;
      if (!*s) break;
      char c = *s++;
      if (c != 'M' && c != 'L') return fail("路径格式不对");
      char *e;
      long a = strtol(s, &e, 10); if (e == s) return fail("路径格式不对");
      s = e;
      long b = strtol(s, &e, 10); if (e == s) return fail("路径格式不对");
      s = e;
      if (labs(a) > 2000 || b < 0 || b > 4000 || !inArea(a * 0.1f, b * 0.1f)) return fail("图案超出可画范围");
      if (!ik(a * 0.1f, b * 0.1f, cfg.penD).ok) return fail("有些点机械臂够不到");
      if (n >= MAX_PTS) return fail("线条太多，请简化图案");
      if (n == 0) c = 'M';
      if (c == 'L') total += hypotf(a * 0.1f - px(n - 1), b * 0.1f - pu(n - 1));
      if (!pts || !store || !store(n, Pt{(int16_t)a, (int16_t)(b + (c == 'M' ? PEN_START : 0))})) return fail("图案存不进板子");
      n++;
    }
    return good();
  }
  bool start() {
    if (st != IDLE) return fail("现在不能开始");
    if (n < 2) return fail("还没有图案");
    for (int i = 0; i < n; i++)   // 上传后可能改过笔径，再查一遍
      if (!ik(px(i), pu(i), cfg.penD).ok) return fail("有些点机械臂够不到");
    idx = 0; done = 0; v = 0; dwell = 0.3f;   // 凸轮可能松着，先等它撑稳
    pausing = stopping = false; hasJob = true;
    st = JOB; ph = P_LIFT;
    return good();
  }
  bool pause() { if (st != JOB || homing()) return fail("现在不能暂停"); pausing = true; return good(); }
  bool resume() {
    if (st != PAUSED) return fail("没有暂停的任务");
    st = JOB; pausing = false; v = 0; ph = resumeDraw ? P_LOWER : P_LIFT;
    return good();
  }
  bool stop() {
    if (st == PAUSED) { finish(); return good(); }
    if (st != JOB) return fail("没有在画");
    if (!homing()) stopping = true;
    return good();
  }
  bool home() {
    if (st == SERVO) { settle(); return good(); }
    if (st != IDLE) return fail("现在不能回零");
    return moveTo(HOME_X, HOME_U, cfg.camTop);
  }
  bool go(float gx, float gu) {
    if (st != IDLE) return fail("现在不能移动");
    if (!inArea(gx, gu) || !ik(gx, gu, cfg.penD).ok) return fail("超出可画范围");
    return moveTo(gx, gu, cam);
  }
  bool pen(float camDeg) {
    if (st != IDLE) return fail("现在不能抬落笔");
    return moveTo(x, u, clampf(camDeg, CAM_MIN, CAM_MAX));
  }
  // 单独调舵机：慢慢转到指定脉宽
  bool servo(int i, float target) {
    if (st != IDLE && st != SERVO) return fail("先启用舵机，并停下来");
    if (i < 0 || i > 2 || !(target >= US_MIN && target <= US_MAX)) return fail("数值不对");
    if (solo && i != C) return fail("现在只能调凸轮");
    if (st == IDLE) for (int j = 0; j < 3; j++) tgt[j] = us[j];
    st = SERVO; tgt[i] = target;
    return good();
  }
  // 校准：告诉程序“这个轴现在就在 deg 度”。记两个相差够大的角度，会连方向和比例一起算
  bool calibrate(int i, float deg) {
    if (st != SERVO) return fail("先转动舵机再记录");
    if (i < 0 || i > 2 || !(deg >= -20 && deg <= 135)) return fail("数值不对");
    if (solo) return fail("先完成凸轮校准");
    if (fabsf(us[i] - tgt[i]) > 0.5f) return fail("等舵机停下再记录");
    Config c = cfg;
    bool two = calHas[i] && fabsf(deg - calDeg[i][0]) >= 40;
    if (two) c.k[i] = (us[i] - calDeg[i][1]) / (deg - calDeg[i][0]);
    c.center[i] = us[i] + (MID[i] - deg) * c.k[i];
    bool ok = c.ok();
    if (two && !ok) { calHas[i] = false; return fail("和预期差太多，检查舵盘有没有装偏，再重新记录"); }
    calHas[i] = true; calDeg[i][0] = deg; calDeg[i][1] = us[i];
    if (ok) { cfg = c; cfgDirty = true; }
    msg = two ? "已校准，已保存" : "记下了，再记另一个角度";   // 舵机装反时，要记完两个角度才算得对
    return true;
  }
  bool setCfg(const char *key, float val) {
    if (st == JOB || st == STARTING || st == MOVE) return fail("停下来再改");
    Config c = cfg;
    if (!strcmp(key, "penD")) c.penD = val;
    else if (!strcmp(key, "speed")) c.speed = val;
    else if (!strcmp(key, "travel")) c.travel = val;
    else if (!strcmp(key, "accel")) c.accel = val;
    else if (!strcmp(key, "camTop")) c.camTop = val;
    else if (!strcmp(key, "camUp")) { c.camUp = val; if (c.camTop < val) c.camTop = val; }
    else if (!strcmp(key, "camDown")) c.camDown = val;
    else if (!strcmp(key, "slackL")) c.slack[0] = val;
    else if (!strcmp(key, "slackR")) c.slack[1] = val;
    else return fail("没有这个设置");
    if (st == PAUSED && !strcmp(key, "penD")) return fail("画完再改笔径");
    if (!c.ok()) return fail("数值超出范围");
    cfg = c; cfgDirty = true;
    return good();
  }
  // 电脑从校准网格的照片反算出来的值，一次写入
  bool setFit(const float *f) {
    if (st != OFF && st != IDLE) return fail("停下来再改");
    Config c = cfg;
    for (int i = 0; i < 2; i++) { c.center[i] = f[i * 3]; c.k[i] = f[i * 3 + 1]; c.slack[i] = f[i * 3 + 2]; }
    if (!c.ok()) return fail("数值超出范围");
    cfg = c; cfgDirty = true;
    if (st == IDLE) settle();
    return good();
  }
  // 换成以前存的校准；其他设置不动
  bool setCal(const float *center, const float *k, const float *slack) {
    if (st != OFF && st != IDLE) return fail("停下来再恢复");
    Config c = cfg;
    for (int i = 0; i < 3; i++) { c.center[i] = center[i]; c.k[i] = k[i]; }
    for (int i = 0; i < 2; i++) c.slack[i] = slack[i];
    if (!c.ok()) return fail("这份记录坏了");
    cfg = c; cfgDirty = true;
    for (bool &h : calHas) h = false;
    if (st == IDLE) settle();
    msg = "校准已恢复";
    return true;
  }
  bool flip(int i) {
    if (st != OFF) return fail("先断开舵机再改方向");
    if (i < 0 || i > 2) return fail("数值不对");
    cfg.k[i] = -cfg.k[i]; calHas[i] = false; cfgDirty = true;
    return good();
  }
  bool resetCal() {
    if (st != OFF) return fail("先断开舵机再恢复");
    cfg = Config(); for (bool &h : calHas) h = false; cfgDirty = true;
    return good();
  }

  // ---------- 每 20 ms 调一次 ----------
  void tick(float dt) {
    switch (st) {
      case OFF: case IDLE: case PAUSED: break;
      case STARTING:   // 三个舵机错开启动，避免同时抢电
        timer += dt;
        active[C] = true;
        if (timer > 0.6f) active[L] = true;
        if (timer > 1.2f) active[R] = true;
        if (timer > 1.9f) {
          known = true;
          if (assembly_) st = SERVO; else { st = MOVE; ph = P_SETTLE; }
        }
        break;
      case SERVO: slew(250, dt); break;
      case MOVE:
        if (ph == P_SETTLE) {   // 从单独调舵机回到正常状态：先抬笔，再归位
          bool up = ease(us[C], usV[C], tgt[C], 500, 1100, dt);
          if (up && slew(300, dt)) { x = HOME_X; u = HOME_U; cam = cfg.camTop; lastA[0] = lastA[1] = NAN; slackNow[0] = slackNow[1] = 0; st = IDLE; }
        } else {
          bool a = moveCam(goCam, dt), b = straight(goX, goU, cfg.travel, dt);
          outputs(dt);
          if (a && b) st = IDLE;
        }
        break;
      case JOB: job(dt); outputs(dt); break;
    }
    // 只有没在干活、笔已经放在纸上时才松劲。抬着时不松：松了会往下滑，再用力就猛顶一下，打齿轮
    bool rest = st == IDLE && cam <= cfg.camDown + 1;
    still = rest && fabsf(us[C] - lastC) < 0.1f ? still + dt : 0;
    lastC = us[C];
  }

 private:
  float camV = 0, usV[3] = {0, 0, 0};   // 凸轮和舵机现在的速度
  bool known = false;                   // 通电后启用过，知道舵机停在哪
  float still = 0, lastC = 0;   // 凸轮停了多久（秒）
  float tgt[3], timer = 0, goX = 0, goU = 0, goCam = 0, dwell = 0;
  float lastA[2] = {NAN, NAN}, slackNow[2] = {0, 0};
  float calDeg[3][2] = {};   // 上一次记录的 {角度, 脉宽}
  bool calHas[3] = {}, assembly_ = false, resumeDraw = false;

  bool good() { msg = ""; return true; }
  bool fail(const char *m) { msg = m; return false; }
  static bool step(float &v, float t, float d) {
    if (fabsf(t - v) <= d) { v = t; return true; }
    v += t > v ? d : -d;
    return false;
  }
  // 慢慢加速、慢慢停。acc = 每秒最多加多少速度
  static bool ease(float &p, float &vel, float t, float vmax, float acc, float dt) {
    float d = t - p, a = fabsf(d);
    if (a < 0.01f) { p = t; vel = 0; return true; }
    float want = fminf(vmax, sqrtf(2 * acc * a)) * (d > 0 ? 1 : -1);
    vel += clampf(want - vel, -acc * 1.5f * dt, acc * 1.5f * dt);
    float s = vel * dt;
    if (s * d > 0 && fabsf(s) >= a) { p = t; vel = 0; return true; }
    p += s;
    return false;
  }
  bool slew(float vmax, float dt) { bool k = true; for (int i = 0; i < 3; i++) k &= ease(us[i], usV[i], tgt[i], vmax, 400, dt); return k; }
  void settle() {
    Angles h = ik(HOME_X, HOME_U, cfg.penD);
    tgt[L] = usFor(L, h.a[L]); tgt[R] = usFor(R, h.a[R]); tgt[C] = usFor(C, cfg.camTop);
    st = MOVE; ph = P_SETTLE; solo = 0;
  }
  bool moveTo(float gx, float gu, float gc) { goX = gx; goU = gu; goCam = gc; v = 0; dwell = 0; st = MOVE; ph = P_TRAVEL; return good(); }
  void finish() { stopping = pausing = false; v = 0; dwell = 0; st = JOB; ph = P_HOME_LIFT; }

  // 当前笔尖位置 -> 三个脉宽
  void outputs(float dt) {
    Angles a = ik(x, u, cfg.penD);
    if (a.ok) for (int i = 0; i < 2; i++) {
      if (!isnan(lastA[i]) && fabsf(a.a[i] - lastA[i]) > 0.004f)   // 换向时把虚位补上，不能一下跳过去
        step(slackNow[i], (a.a[i] > lastA[i] ? 0.5f : -0.5f) * cfg.slack[i], 40 * dt);
      lastA[i] = a.a[i];
      us[i] = usFor(i, a.a[i] + slackNow[i]);
    }
    us[C] = usFor(C, cam);
  }
  bool moveCam(float t, float dt) { return ease(cam, camV, t, 70, 150, dt); }

  // 走一步，自动限制舵机转速（度/秒）
  void advanceTo(float nx, float nu, float dt) {
    Angles a = ik(x, u, cfg.penD), b = ik(nx, nu, cfg.penD);
    if (!b.ok) return;
    float d = fmaxf(fabsf(a.a[0] - b.a[0]), fabsf(a.a[1] - b.a[1])), lim = 150 * dt;
    if (a.ok && d > lim) { float f = lim / d; nx = x + (nx - x) * f; nu = u + (nu - u) * f; v *= f; }
    x = nx; u = nu;
  }
  bool straight(float tx, float tu, float vmax, float dt) {
    float d = hypotf(tx - x, tu - u);
    if (d < 0.02f) { x = tx; u = tu; v = 0; return true; }
    v = fminf(fminf(v + cfg.accel * dt, vmax), sqrtf(2 * cfg.accel * d) + 1);
    float s = fminf(v * dt, d);
    advanceTo(x + (tx - x) * s / d, u + (tu - u) * s / d, dt);
    return false;
  }
  // 起点往后退 2.5 mm 的位置；够不到就不退
  bool runIn(float &ax, float &au) const {
    if (idx + 1 >= n || isStart(idx + 1)) return false;
    float dx = px(idx + 1) - px(idx), du = pu(idx + 1) - pu(idx), d = hypotf(dx, du);
    if (d < 0.01f) return false;
    ax = px(idx) - dx / d * 2.5f; au = pu(idx) - du / d * 2.5f;
    Angles a = ik(ax, au, cfg.penD);
    if (!a.ok) return false;
    for (int i = 0; i < 2; i++) { float w = cfg.center[i] + (a.a[i] - MID[i]) * cfg.k[i]; if (w < US_MIN || w > US_MAX) return false; }
    return true;
  }
  bool strokeEnd(int i) const { return i + 1 >= n || isStart(i + 1); }

  // 在前面的拐角前提前减速
  float lookahead() const {
    float best = cfg.speed, d = 0, cx = x, cu = u, need = cfg.speed * cfg.speed / (2 * cfg.accel) + 1;
    for (int j = idx; j < n && j < idx + 80 && d < need; j++) {
      float ax = px(j) - cx, au = pu(j) - cu, la = hypotf(ax, au), vj = 1.5f;
      d += la;
      if (!strokeEnd(j)) {
        float bx = px(j + 1) - px(j), bu = pu(j + 1) - pu(j), lb = hypotf(bx, bu);
        float c = la > 1e-3f && lb > 1e-3f ? (ax * bx + au * bu) / (la * lb) : 1;
        vj = c <= 0 ? 1.5f : 1.5f + (cfg.speed - 1.5f) * c * c * c * c;
        // 弯越小走得越慢，不然转小圈时手臂会急着换方向
        float turn = acosf(clampf(c, -1, 1)), seg = fmaxf(fminf(hypotf(px(j) - (j ? px(j - 1) : cx), pu(j) - (j ? pu(j - 1) : cu)), lb), 0.05f);
        if (turn > 0.02f) vj = fmaxf(1.5f, fminf(vj, sqrtf(1.5f * cfg.accel * seg / turn)));
      }
      best = fminf(best, sqrtf(vj * vj + 2 * cfg.accel * d));
      if (strokeEnd(j)) break;
      cx = px(j); cu = pu(j);
    }
    return best;
  }

  void job(float dt) {
    bool halt = pausing || stopping;
    switch (ph) {
      case P_LIFT:
        // 第一笔之前、暂停和停止时彻底抬起；笔画之间只小抬
        if (!moveCam(halt || idx == 0 || idx >= n ? cfg.camTop : cfg.camUp, dt)) { dwell = 0.2f; break; }
        if ((dwell -= dt) > 0) break;
        if (stopping) { finish(); break; }
        if (pausing) { park(false); break; }
        if (idx >= n) { finish(); break; }
        ph = P_TRAVEL; v = 0;
        break;
      case P_TRAVEL:
        if (halt && v < 5) { ph = P_LIFT; break; }
        if (halt) { v = 0; break; }
        {
          float ax, au;
          bool run = runIn(ax, au);
          if (!straight(run ? ax : px(idx), run ? au : pu(idx), cfg.travel, dt)) break;
          ph = P_RUNIN; v = 0;
        }
        break;
      case P_RUNIN:   // 笔还抬着，顺着笔画的方向走到起点，齿轮间隙先吃掉，落笔才准
        if (halt) { ph = P_LIFT; v = 0; break; }
        if (straight(px(idx), pu(idx), 12, dt)) { ph = P_LOWER; dwell = 0.15f; }
        break;
      case P_LOWER:
        if (halt) { if (moveCam(cfg.camTop, dt)) { if (stopping) finish(); else park(resumeDraw); } break; }
        if (!moveCam(cfg.camDown, dt)) { dwell = 0.2f; break; }
        if ((dwell -= dt) > 0) break;
        if (!resumeDraw) idx++;
        resumeDraw = false; v = 0; ph = P_DRAW;
        break;
      case P_DRAW: {
        if (idx >= n || isStart(idx)) { ph = P_LIFT; dwell = 0.12f; v = 0; break; }
        float want = halt ? 0 : lookahead();
        v = v < want ? fminf(v + cfg.accel * dt, want) : halt ? fmaxf(v - cfg.accel * dt, 0) : want;
        if (halt && v <= 0.01f) {
          if (stopping) finish();
          else { resumeDraw = true; ph = P_LOWER; }   // 先抬笔再停
          break;
        }
        float s = v * dt, nx = x, nu = u;
        int j = idx;
        while (j < n && !isStart(j)) {
          float d = hypotf(px(j) - nx, pu(j) - nu);
          if (d > s) { nx += (px(j) - nx) * s / d; nu += (pu(j) - nu) * s / d; break; }
          s -= d; nx = px(j); nu = pu(j); j++;
        }
        // 转得太快就缩短这一步，沿原路线重算
        Angles a = ik(x, u, cfg.penD), b = ik(nx, nu, cfg.penD);
        float m = b.ok ? fmaxf(fabsf(a.a[0] - b.a[0]), fabsf(a.a[1] - b.a[1])) : 0;
        if (m > 150 * dt) { v *= 150 * dt / m; break; }
        done += v * dt; idx = j; x = nx; u = nu;
        break;
      }
      case P_HOME_LIFT:
        if (moveCam(cfg.camTop, dt)) { ph = P_HOME; v = 0; }
        break;
      case P_HOME:
        if (straight(HOME_X, HOME_U, cfg.travel, dt)) st = IDLE;
        break;
      default: break;
    }
  }
  void park(bool drawing) { resumeDraw = drawing; pausing = false; v = 0; st = PAUSED; }
};
}  // namespace fb
