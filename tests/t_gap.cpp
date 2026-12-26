// 模拟：舵机有死区和齿隙，看不同速度、不同补偿下画出来差多少
#include <cmath>
#include <cstdio>
#include <vector>
#include "core.h"
using namespace fb; Pt buf[MAX_PTS];
struct Res{double rms,mx;int sec;};
Res sim(float speed,float slack,float gap,float dead,bool line){
  Plotter p;p.pts=buf;p.store=[](int i,Pt q){buf[i]=q;return true;};auto&c=p.cfg;c.center[0]=1644.6;c.center[1]=1098.9;c.center[2]=1908;c.k[0]=12.25;c.k[1]=-11.8;c.k[2]=8.28;c.penD=12;c.camUp=50;c.camDown=20;c.speed=speed;c.slack[0]=c.slack[1]=slack;
  std::string s;char w[40];
  if(line)s="M -320 1200 L 300 1200 ";else for(int i=0;i<=40;i++){float a=i*2*M_PI/40;snprintf(w,40,"%c %d %d ",i?'L':'M',(int)(90*cos(a)),(int)(1220+90*sin(a)));s+=w;}
  p.enable(false);for(int i=0;i<300;i++)p.tick(.02f);p.add(s.c_str());p.start();
  float m[2]={p.us[0],p.us[1]},o[2];for(int i=0;i<2;i++)o[i]=p.angleOf(i);double q=0,mx=0;int n=0,t=0;
  for(;p.st!=IDLE&&t<20000;t++){p.tick(.02f);
    for(int i=0;i<2;i++){float e=p.us[i]-m[i];if(fabsf(e)>dead)m[i]+=e>0?e-dead*.3f:e+dead*.3f; // 死区外才动，一动就走一小步
      float a=MID[i]+(m[i]-c.center[i])/c.k[i];if(a-o[i]>gap/2)o[i]=a-gap/2;else if(o[i]-a>gap/2)o[i]=a+gap/2;}
    if(p.ph==P_DRAW&&p.st==JOB){float x,u;fk(o[0],o[1],c.penD,x,u);double d=line?u-120:hypot(x,u-122)-9;q+=d*d;mx=fmax(mx,fabs(d));n++;}}
  return{sqrt(q/n),mx,t/50};
}
int main(){for(float v:{8.f,14.f,20.f,28.f,36.f}){auto r=sim(v,0,1,5,true);printf("直线 速度%2.0f: 偏差 %.2f 最大 %.2f mm\n",v,r.rms,r.mx);}
 for(float s:{0.f,.6f,1.2f,1.8f,2.4f,3.f}){auto r=sim(15,s,1.8f,5,false);printf("圆 补偿%.1f（真实间隙1.8）: 偏差 %.2f 最大 %.2f\n",s,r.rms,r.mx);}}
