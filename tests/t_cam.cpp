#include <cmath>
#include <cassert>
#include "core.h"
using namespace fb;
Pt buf[MAX_PTS]; Plotter p; float worst=0,accm=0,pv[3];
void tk(){float b[3]={p.us[0],p.us[1],p.us[2]};p.tick(.02f);for(int i=0;i<3;i++){float v=(p.us[i]-b[i])/.02f/fabsf(p.cfg.k[i]);worst=fmaxf(worst,fabsf(v));if(p.active[i])accm=fmaxf(accm,fabsf(v-pv[i])/.02f);pv[i]=v;}}
void run(float s){for(int i=0;i<s*50;i++)tk();}
void cam(float a){assert(p.servo(2,p.usFor(2,a)));run(7);}
int main(){
  p.pts=buf;p.store=[](int i,Pt q){buf[i]=q;return true;};
  auto&c=p.cfg;c.center[0]=1644.6;c.center[1]=1098.9;c.center[2]=1908;c.k[0]=12.25;c.k[1]=-11.8;c.k[2]=8.28;c.penD=12;c.camUp=55;c.camDown=34;assert(c.ok());
  assert(p.enable(false));run(4);assert(p.st==IDLE&&fabs(p.cam-105)<.1&&p.out(2)>0&&p.out(0)>0);
  assert(p.camCal());run(4);assert(p.out(2)>0);
  cam(30);assert(p.camSet(0)&&p.solo==3);cam(33);assert(!p.camSet(1));cam(50);assert(p.camSet(1)&&p.solo==7);
  cam(45);assert(!p.camSet(2));cam(95);assert(p.camSet(2)&&p.solo==15&&fabs(c.camTop-95)<.1);
  assert(p.home());run(4);assert(p.st==IDLE&&fabs(p.cam-95)<.1);
  assert(p.pen(50));run(5);assert(p.out(2)>0); assert(p.pen(95));run(5);assert(p.out(2)>0);assert(p.pen(30));run(5);assert(p.out(2)==0);assert(p.pen(95));run(5);   // 半高不松，最高才松
  worst=accm=0;
  assert(p.begin()&&p.add("M -300 1000 L 300 1000 M 300 1500 L -300 1500 M 0 1000 L 0 1500")&&p.start());
  int small=0,top=0;for(int i=0;i<4000&&p.st!=IDLE;i++){tk();if(p.st==JOB){assert(p.out(2)>0);if(p.ph==P_TRAVEL){if(p.idx==0){assert(p.cam>94);top++;}else{assert(fabs(p.cam-50)<.1);small++;}}if(p.ph==P_DRAW)assert(fabs(p.cam-30)<.1);if(p.ph==P_HOME)assert(p.cam>94);}}
  assert(p.st==IDLE&&small&&top); printf("画图时最快 %.0f 度/秒，加速度最大 %.0f 度/秒2\n",worst,accm);
  assert(p.start());run(3);assert(p.pause());run(4);assert(p.st==PAUSED&&fabs(p.cam-95)<.1&&p.out(2)>0);assert(p.resume());run(1.2);
  p.estop();float a=p.us[0],b=p.us[2];assert(p.enable(false));tk();assert(p.us[0]==a&&p.us[2]==b);worst=0;run(8);assert(p.st==IDLE&&fabs(p.cam-95)<.1);printf("重新启用时最快 %.0f 度/秒\n",worst); // 从断开的位置慢慢回去
  p.estop();assert(p.camCal());run(6);assert(p.st==SERVO&&p.solo==1);p.estop();
  assert(p.enable(true));run(6);assert(p.st==SERVO&&p.out(2)>0);
  p.estop();assert(p.setCfg("camUp",120)==true&&c.camTop==120&&!0); puts("全过");
}
