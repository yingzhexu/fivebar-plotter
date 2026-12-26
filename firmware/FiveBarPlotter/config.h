// 五连杆写字机：要改的东西都在这个文件里
#pragma once

// ---------- Wi-Fi 热点 ----------
#define AP_SSID "FiveBar-Plotter"
#define AP_PASS "draw-with-me"   // 至少 8 位，建议改成自己的

// ---------- 接线 ----------
#define PIN_LEFT  25   // 左舵机橙线 D25
#define PIN_RIGHT 26   // 右舵机橙线 D26（左右接反了，就把这两个数字对调）
#define PIN_LIFT  27   // 抬笔舵机橙线 D27

// ---------- 机械尺寸，必须和 3D 设计一致（mm） ----------
#define ARM_SPAN  72.0f    // 两个舵机轴的间距
#define ARM_DRIVE 75.0f    // 主动臂
#define ARM_ROD   125.0f   // 从动臂
#define PEN_REF_D 10.0f    // 正好夹在转轴中心的笔径

// ---------- 可画范围（mm）：x 左右，u 离舵机轴的前后距离 ----------
#define AREA_X    50.0f
#define AREA_U0   72.0f
#define AREA_U1   172.0f
