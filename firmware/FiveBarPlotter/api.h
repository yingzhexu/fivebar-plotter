// 网页接口：ESP32 和电脑模拟器共用
#pragma once
#include "core.h"

namespace fb {
struct Reply { int code; std::string body; };
typedef std::string (*ArgFn)(const char *);

inline std::string stateJson(const Plotter &p, const char *extra) {
  char b[900];
  const Config &c = p.cfg;
  static const char *names[] = {"off", "starting", "idle", "job", "paused", "move", "servo"};
  snprintf(b, sizeof b,
    "{\"st\":\"%s\",\"x\":%.2f,\"u\":%.2f,\"cam\":%.1f,\"a\":[%.2f,%.2f,%.2f],\"us\":[%.0f,%.0f,%.0f],"
    "\"n\":%d,\"done\":%.1f,\"total\":%.1f,\"pausing\":%d,\"ending\":%d,\"solo\":%d,"
    "\"cfg\":{\"penD\":%.1f,\"speed\":%.0f,\"travel\":%.0f,\"accel\":%.0f,\"camTop\":%.0f,\"camUp\":%.0f,\"camDown\":%.0f,\"slackL\":%.1f,\"slackR\":%.1f,"
    "\"center\":[%.0f,%.0f,%.0f],\"k\":[%.2f,%.2f,%.2f]},\"note\":\"%s\"}",
    names[p.st], p.x, p.u, p.cam, p.angleOf(0), p.angleOf(1), p.angleOf(2), p.us[0], p.us[1], p.us[2],
    p.n, p.done, p.total, p.pausing, p.st == JOB && p.homing(), p.solo,
    c.penD, c.speed, c.travel, c.accel, c.camTop, c.camUp, c.camDown, c.slack[0], c.slack[1],
    c.center[0], c.center[1], c.center[2], c.k[0], c.k[1], c.k[2], extra);
  return b;
}

// 只处理 POST 命令；读状态用 stateJson
inline Reply command(Plotter &p, const std::string &path, ArgFn arg) {
  auto num = [&](const char *k, float &v) { std::string s = arg(k); char *e; v = strtof(s.c_str(), &e); return !s.empty() && *e == 0 && isfinite(v); };
  float a = 0, b = 0;
  bool ok;
  if (path == "/api/begin") ok = p.begin();
  else if (path == "/api/add") ok = p.add(arg("plain").c_str());
  else if (path == "/api/start") ok = p.start();
  else if (path == "/api/pause") ok = p.pause();
  else if (path == "/api/resume") ok = p.resume();
  else if (path == "/api/stop") ok = p.stop();
  else if (path == "/api/estop") ok = p.estop();
  else if (path == "/api/enable") ok = p.enable(arg("assembly") == "1");
  else if (path == "/api/camcal") ok = p.camCal();
  else if (path == "/api/camset" && num("up", a)) ok = p.camSet(a > 1 ? 2 : a > 0 ? 1 : 0);
  else if (path == "/api/home") ok = p.home();
  else if (path == "/api/reset") ok = p.resetCal();
  else if (path == "/api/go" && num("x", a) && num("u", b)) ok = p.go(a, b);
  else if (path == "/api/pen" && num("cam", a)) ok = p.pen(a);
  else if (path == "/api/servo" && num("i", a) && num("us", b)) ok = p.servo((int)a, b);
  else if (path == "/api/cal" && num("i", a) && num("deg", b)) ok = p.calibrate((int)a, b);
  else if (path == "/api/flip" && num("i", a)) ok = p.flip((int)a);
  else if (path == "/api/set" && num("v", a)) ok = p.setCfg(arg("k").c_str(), a);
  else return {400, "{\"ok\":false,\"msg\":\"命令不对\"}"};
  return {ok ? 200 : 409, std::string("{\"ok\":") + (ok ? "true" : "false") + ",\"msg\":\"" + p.msg + "\"}"};
}
}  // namespace fb
