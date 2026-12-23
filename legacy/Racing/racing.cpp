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
double road(double s){return 12*sin(s*.019)+5*sin(s*.036);}
struct P{double x,y,z;};
int w,h;double f,H,S,X,A;vector<double>Z;vector<int>C;
P project(double x,double y,double s){double z=s-S;return {w*.5+f*((x-X)/z-A),H+f*.49*(1.55-y)/z,1/z};}
void tri(P a,P b,P c,int col){double u=b.x-a.x,v=b.y-a.y,r=c.x-a.x,t=c.y-a.y,d=u*t-v*r;if(abs(d)<1e-7)return;
for(int y=max(0,(int)ceil(min({a.y,b.y,c.y})));y<=min(double(h-1),max({a.y,b.y,c.y}));y++)for(int x=max(0,(int)ceil(min({a.x,b.x,c.x})));x<=min(double(w-1),max({a.x,b.x,c.x}));x++){
double i=((x-a.x)*t-(y-a.y)*r)/d,j=((y-a.y)*u-(x-a.x)*v)/d;if(i<0||j<0||i+j>1)continue;double z=a.z+i*(b.z-a.z)+j*(c.z-a.z);int k=y*w+x;if(z>Z[k])Z[k]=z,C[k]=col;}}
void frame(){f=min(w*.84,h*1.65);H=h*.42;Z.assign(w*h,0);C.resize(w*h);
for(int y=0;y<h;y++)for(int x=0;x<w;x++){int k=y*w+x;double a=(x-w*.5)/f+A,b=(H-y)*2/f,m=.23+.1*sin(9*a)+.035*sin(34*a)+.012*sin(112*a),l=hypot(a-.19,b-.51);
if(y<=H){C[k]=b<m?(b>m*.81?10:4):l<.065?15:((x*331+y*719+x*y)%521==1?13:int(1+5*exp(-b*3)+4*exp(-l*7)));continue;}
double z=-1.55/b,s=S+z,p=X+a*z,q=abs(p-road(s)),beam=max(0.,1-pow((a-A)/(.32+1/z),2.))*exp(-z/36)*min(1.,z/3);Z[k]=1/z;int n=(int(floor(p*8))*31^int(s*6))&1;
C[k]=q>4.3?16+int(3+beam*6)+n:32+int(3+beam*8)+n;
if(abs(q-4)<.105||(q<.085&&fmod(s,9.)<4))C[k]=32+int(8+7*beam);if(z>135)C[k]=5;}
for(int i=int(S/3)+1;i<S/3+46;i++)for(int side:{-1,1})for(int row=0;row<3;row++){
double s=i*3+row*.91+side*.4;if(s-S<1)continue;double x=road(s)+side*(6+row*4+1.35*sin(i*76+row)),height=6+2*sin(i*39+side+row)+row;
for(int layer=0;layer<4;layer++){double y=layer?height*(layer*.18-.05):0,R=layer?2.45-layer*.4:.15;P top=project(x,layer?y+height*.48:height*.55,s);for(int j=0;j<6;j++){auto base=[&](int n){double a=n*1.04719755;return project(x+R*cos(a),y,s+R*sin(a));};if(s-S>R+.2)tri(top,base(j),base(j+1),16+int(1+layer+(j%3)+min(3.,(s-S)/35)));}}
if(!row&&i%4==0){x=road(s)+side*4.55;auto p=[&](double dx,double y){return project(x+dx,y,s);};tri(p(-.11,0),p(.11,0),p(0,1.1),10);tri(p(-.13,.77),p(.13,.77),p(0,1.02),side>0?63:47);}}
string out="\033[H";int last=-1;for(int k=0;k<w*h;k++){if(k&&k%w==0)out+="\r\n";int c=C[k],n=c%16;if(last!=c){char buf[48];int g=c/16;snprintf(buf,48,"\033[38;2;%d;%d;%dm",g==3?255:n*(g==1?8:g==2?17:13),g==3?55:n*(g==1?15:16),g==3?22:n*(g==2?12:17));out+=buf;last=c;}out+=" .,:;~-+ioxX%#@M"[n];}fwrite(out.data(),1,out.size(),stdout);}
int main(int argc,char**){termios old{},raw{};bool test=argc>1;if(!test){if(tcgetattr(0,&old))return 1;raw=old;cfmakeraw(&raw);tcsetattr(0,TCSANOW,&raw);}for(int sig:{SIGINT,SIGTERM,SIGHUP})signal(sig,[](int){stop=1;});printf("\033[?1049h\033[?25l");double speed=0,target=0,offset=0,time=0;using Clock=chrono::steady_clock;auto prev=Clock::now();while(!stop){auto now=Clock::now();double dt=min(.12,chrono::duration<double>(now-prev).count());prev=now;winsize ws{};ioctl(1,TIOCGWINSZ,&ws);w=ws.ws_col?ws.ws_col-1:120;h=ws.ws_row?ws.ws_row-1:90;if(w<10||h<5)break;
pollfd fd{0,POLLIN,0};while(!test&&poll(&fd,1,0)>0){char c;if(read(0,&c,1)!=1){stop=1;break;}switch(c){case 'A':case 'w':target=min(55.,target+5);break;case 'B':case 's':target=max(0.,target-7);break;case 'D':case 'a':offset-=.65;break;case 'C':case 'd':offset+=.65;break;case ' ':target=0;break;case 'r':S=time=speed=target=offset=0;break;case 'q':case 3:stop=1;}}
offset=clamp(offset,-5.,5.);if(S<2000){speed+=clamp((abs(offset)>4?min(target,9.):target)-speed,-14*dt,6*dt);if(speed>0||S>0)time+=dt;S=min(2000.,S+dt*speed);}else speed=0;X=road(S)+offset;A=(road(S+10)-road(S))/10;frame();char line[160];snprintf(line,160,"%s %03d km/h  %04d/2000m  %.1fs  UP/DOWN speed  L/R steer  R reset Q quit",S>=2000?"FINISH":"ASCII RACING",int(speed*3.6),int(S),time);printf("\r\n\033[0m\033[K%.*s",w,line);fflush(stdout);if(test)break;usleep(40000);}printf("\033[0m\033[?25h\033[?1049l");if(!test)tcsetattr(0,TCSANOW,&old);}
