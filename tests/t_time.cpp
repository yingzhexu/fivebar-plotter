#include <cmath>
#include <cstdio>
#include "core.h"
using namespace fb;Pt buf[MAX_PTS];
int main(){Plotter p;p.pts=buf;p.store=[](int i,Pt q){buf[i]=q;return true;};auto&c=p.cfg;c.center[0]=1644.6;c.center[1]=1098.9;c.center[2]=1908;c.k[0]=12.25;c.k[1]=-11.8;c.k[2]=8.28;c.penD=12;c.camUp=50;c.camDown=20;c.camTop=91;
 p.enable(false);for(int i=0;i<300;i++)p.tick(.02f);int T[2]={0,0};char w[40];
 for(int m=0;m<2;m++)for(int i=0;i<(m?6:5);i++){std::string s;auto P=[&](char k,double x,double y){snprintf(w,40,"%c %d %d ",k,(int)round(x*10),(int)round((y+72)*10));s+=w;};
  if(!m){float sp[]={8,14,20,28,36};c.speed=sp[i];double y=22+i*16;P('M',-44,y-3);P('L',-40,y);P('L',-44,y+3);P('M',-32,y);P('L',30,y);for(int k=0;k<=36;k++)P(k?'L':'M',-32+k*62/36.,y+6+2.5*sin(k*M_PI/6));}
  else{c.speed=20;c.slack[0]=c.slack[1]=i*.8;double x=(i%3-1)*28,y=i<3?38:78;P('M',x-2,y-20);P('L',x+2,y-14);for(int k=0;k<=48;k++)P(k?'L':'M',x+10*cos(k*M_PI/24),y+10*sin(k*M_PI/24));P('M',x-5,y-5);P('L',x+5,y-5);P('L',x+5,y+5);P('L',x-5,y+5);P('L',x-5,y-5);}
  if(!p.begin()||!p.add(s.c_str())||!p.start()){printf("不行 %d %d %s\n",m,i,p.msg);return 1;}int t=0;for(;p.st!=IDLE&&t<30000;t++){p.tick(.02f);for(int j=0;j<2;j++)if(p.us[j]<=501||p.us[j]>=2499){printf("到极限 %d %d\n",m,i);return 1;}}T[m]+=t/50;}
 printf("第1步 %d 秒，第2步 %d 秒\n",T[0],T[1]);}
