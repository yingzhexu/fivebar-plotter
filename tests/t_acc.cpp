#include <cmath>
#include <cstdio>
#include "core.h"
using namespace fb;
Pt buf[MAX_PTS];
int main(int n,char**v){
  static const char*PN[]={"抬笔","空走","落笔","画线","归位抬笔","归位","启用"};
  Plotter p;p.pts=buf;p.store=[](int i,Pt q){buf[i]=q;return true;};auto&c=p.cfg;
  c.center[0]=1644.6;c.center[1]=1098.9;c.center[2]=1908;c.k[0]=12.25;c.k[1]=-11.8;c.k[2]=8.28;c.penD=12;c.camUp=55;c.camDown=34;if(n>1)c.accel=atof(v[1]);if(n>2)c.travel=atof(v[2]);
  p.enable(false);for(int i=0;i<300;i++)p.tick(.02f);
  std::string s;char w[40];
  for(int i=0;i<=120;i++){float a=i*2*M_PI/120;snprintf(w,40,"%c %d %d ",i?'L':'M',(int)(300*cos(a)),(int)(1220+300*sin(a)));s+=w;}
  for(int i=0;i<=5;i++){float a=i*4*M_PI/5;snprintf(w,40,"%c %d %d ",i?'L':'M',(int)(300*sin(a)),(int)(1220-300*cos(a)));s+=w;}
  s+="M -350 800 L 350 800 L 350 1600 L -350 1600 L -350 800 ";
  for(int i=0;i<=24;i++){float a=i*2*M_PI/24;snprintf(w,40,"%c %d %d ",i?'L':'M',(int)(-200+40*cos(a)),(int)(1000+40*sin(a)));s+=w;}
  p.add(s.c_str());if(!p.start()){puts(p.msg);return 1;}
  float mv[7][2]={},ma[7][2]={},pv[3]={};int t=0;
  for(;p.st!=IDLE&&t<60000;t++){float b[3]={p.us[0],p.us[1],p.us[2]};p.tick(.02f);int h=p.ph;for(int i=0;i<3;i++){float q=(p.us[i]-b[i])/.02f/fabsf(c.k[i]);int g=i==2;mv[h][g]=fmaxf(mv[h][g],fabsf(q));ma[h][g]=fmaxf(ma[h][g],fabsf(q-pv[i])/.02f);pv[i]=q;}}
  printf("共 %d 秒\n",t/50);for(int h=0;h<6;h++)printf("%s: 手臂 %.0f度/秒 加速%.0f | 凸轮 %.0f 加速%.0f\n",PN[h],mv[h][0],ma[h][0],mv[h][1],ma[h][1]);
}
