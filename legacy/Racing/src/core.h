#include <algorithm>
#include <cmath>
#include <cstdio>
#include <vector>
#include <string>
#include <chrono>
#include <termios.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <poll.h>
#include <signal.h>
using namespace std;
volatile sig_atomic_t stop=0;
vector<unsigned char> glowMask;double roll=0,pitch=0;bool reverseGear=false;struct P{double x,y,z;double a=0,b=0,d=1;};
int w,h;double f,H,S,X,A;vector<double>Z;vector<int>C;vector<unsigned char>G,RF;double camRise=0;
#include "track.h"
double rise(double);
#include "drive.h"
P project(double x,double y,double s){double dx=x-X,dz=s-S,z=dx*sin(A)+dz*cos(A);double a=dx*cos(A)-dz*sin(A),b=2.85+camRise-y,q=1/max(.15,z);return {w*.5+f*a*q,H+f*aspect*b*q,q,a,b,z};}
void raster(P a,P b,P c,int col){double u=b.x-a.x,v=b.y-a.y,r=c.x-a.x,t=c.y-a.y,d=u*t-v*r;if(!isfinite(d)||abs(d)<1e-7)return;
for(int y=max(0,(int)ceil(min({a.y,b.y,c.y})));y<=min(double(h-1),max({a.y,b.y,c.y}));y++)for(int x=max(0,(int)ceil(min({a.x,b.x,c.x})));x<=min(double(w-1),max({a.x,b.x,c.x}));x++){
double i=((x-a.x)*t-(y-a.y)*r)/d,j=((y-a.y)*u-(x-a.x)*v)/d;if(i<0||j<0||i+j>1)continue;double z=a.z+i*(b.z-a.z)+j*(c.z-a.z);int k=y*w+x;if(z>Z[k])Z[k]=z,C[k]=col,G[k]=3,glowMask[k]=(col==60||col==63)?2:0;}}

void tri(P a,P b,P c,int col){if(min({a.d,b.d,c.d})>=.15){raster(a,b,c,col);return;}P out[6],p=c;int n=0;for(P q:{a,b,c}){if((p.d>=.15)!=(q.d>=.15)){double t=(.15-p.d)/(q.d-p.d);out[n++]={w*.5+f*(p.a+t*(q.a-p.a))/.15,H+f*aspect*(p.b+t*(q.b-p.b))/.15,1/.15};}if(q.d>=.15)out[n++]=q;p=q;}for(int i=2;i<n;i++)raster(out[0],out[i-1],out[i],col);}
