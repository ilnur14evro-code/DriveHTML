#include <fcntl.h>
#include <thread>
double km=0;int lod=0;bool rot=false; double aspect=.49;
#include "core.h"
#include "world.h"
#include "car.h"
#include "screen.h"
#include "draw.h"
#include "scene.h"
char touch(int x,int y,int W,int H){if(y<H/3)return x<W/2?' ':'w';return x<W/3?'a':x>2*W/3?'d':'s';}
int main(int argc,char**){termios old{},raw{};bool test=argc>1;if(!test){if(tcgetattr(0,&old))return 1;raw=old;cfmakeraw(&raw);tcsetattr(0,TCSANOW,&raw);}for(int sig:{SIGINT,SIGTERM,SIGHUP})signal(sig,[](int){stop=1;});signal(SIGPIPE,SIG_IGN);int flags=fcntl(1,F_GETFL);fcntl(1,F_SETFL,flags|O_NONBLOCK);bool help=false;char held=0;vector<double> intervals;long cmds=0;printf("\033[?1049h\033[?25l\033[?1000h\033[?1006h");double speed=0,target=0,time=0;using Clock=chrono::steady_clock;auto prev=Clock::now();fflush(stdout);auto begin=prev;{FrameWriter writer;auto paceDeadline=begin;bool eco=getenv("RACE_ECO")!=nullptr;auto period=chrono::microseconds(eco?50000:33333);paceFPS=1e6/period.count();long prevLate=0;while(!stop){auto now=Clock::now();double dt=min(.12,chrono::duration<double>(now-prev).count());prev=now;if(getenv("RACE_BENCH")&&intervals.size()<200000)intervals.push_back(dt*1000);winsize ws{};ioctl(1,TIOCGWINSZ,&ws);w=ws.ws_col?ws.ws_col-1:120;h=ws.ws_row?ws.ws_row-1:90;if(w<10||h<5)break;
rot=getenv("RACE_ROT")?atoi(getenv("RACE_ROT"))!=0:w<h*1.65;
double cell=ws.ws_xpixel&&ws.ws_ypixel&&ws.ws_col?double(ws.ws_xpixel)*ws.ws_row/ws.ws_ypixel/ws.ws_col:.49;
if(getenv("RACE_CELL"))cell=atof(getenv("RACE_CELL"));if(!(cell>.25&&cell<1))cell=.49;aspect=rot?1/cell:cell;if(rot)swap(w,h);
int cap=getenv("RACE_W")?max(60,atoi(getenv("RACE_W"))):w;if(w>cap){h=min(h,max(1,h*cap/w));w=cap;}
pollfd fd{0,POLLIN,0};while(!test&&poll(&fd,1,0)>0){char c;if(read(0,&c,1)!=1){stop=1;break;}static string seq;
if(c==27){seq=c;continue;}
if(!seq.empty()){
 seq+=c;if(seq=="\033[")continue;
 if(seq=="\033[M"|| (seq.size()>3&&seq[2]=='M')){if(seq.size()<6)continue;
 int x=(unsigned char)seq[4]-32,y=(unsigned char)seq[5]-32,b=(unsigned char)seq[3]-32;seq.clear();if((b&3)!=0)continue;c=rot?touch(w+1-y,x,w,h):touch(x,y,w,h);
 }else if(seq.size()>=3&&seq[2]=='<'){if(seq.size()>40){seq.clear();continue;}if(c!='M'&&c!='m')continue;int b,x,y;if(c=='m'){if(held==97||held==100)hold=min(hold,.16);held=0;seq.clear();continue;}bool ok=sscanf(seq.c_str()+3,"%d;%d;%d",&b,&x,&y)==3&&(b==0||b==32);seq.clear();if(!ok)continue;held=c=rot?touch(w+1-y,x,w,h):touch(x,y,w,h);
 }else seq.clear();}
switch(c){case 'm':overview=!overview;break;case '?':help=!help;break;case 'A':case 'w':target=min(55.,target+5);break;case 'B':case 's':target=speed>.3||target>0?max(0.,target-7):max(-8.,target-7);break;case 'D':case 'a':steer=-1;hold=.22;break;case 'C':case 'd':steer=1;hold=.22;break;case ' ':target=0;break;case 'r':px=startX();pz=startZ();yaw=cam=startYaw();held=0;gate=1;lastU=8;lapTime=acc=wheel=rate=sideV=roll=pitch=0;lap=1;time=speed=target=steer=hold=0;break;case 'q':case 3:stop=1;}}
if(stop)break;if(getenv("RACE_REPLAY")){dt=1./30;if(benchN>=900)break;target=benchN<90?0:benchN<510?23:benchN<600?0:14;if(benchN>=270){steer=benchN<510?-.15:1;hold=.2;}}if(held&& !getenv("RACE_PULSE")){if(held=='w')target=min(55.,target+dt*9);if(held=='s')target=max(0.,target-dt*18);if(held=='a'||held=='d')hold=.2;}moveCar(dt,target,speed);km=abs(speed)*3.6;time+=dt;if(getenv("RACE_LOD"))lod=clamp(atoi(getenv("RACE_LOD")),0,2);frame(speed*(target-speed)<0);char line[160];snprintf(line,160,"ASCII RACING %d km/h | %s | LAP %d | TOP STOP / GAS   BELOW LEFT / BRAKE / RIGHT  Q quit",int(speed*3.6),abs(lat(px,pz))>4.3?"DIRT":"ROAD",lap);static string oldLine;string status="L"+to_string(lap)+" "+to_string(int(lapTime))+"s "+to_string(int(speed*3.6))+" km/h "+(help?"STOP/GAS | LEFT/BRAKE/RIGHT":"? help M map Q quit");status="\033["+to_string(h+1)+";1H\033[0m\033[K"+status.substr(0,w);if(status!=oldLine||packet.find("\033[2J")!=string::npos)packet+=status;oldLine=status;if(getenv("RACE_BENCH"))cmds+=count(packet.begin(),packet.end(),char(27));if(!writer.submit())break;if(test)break;static double avg=22;static int frames=0;static double lastCalc=0;avg=.9*avg+.1*(benchFrame-lastCalc);lastCalc=benchFrame;
if(++frames%90==0)lod=clamp(lod+(avg>30)-(avg<17),0,2);
paceDeadline+=period;auto ready=Clock::now();if(ready>paceDeadline){++lateFrames;paceDeadline=ready;}else{this_thread::sleep_until(paceDeadline);sleepMS+=chrono::duration<double,milli>(Clock::now()-ready).count();}
// держим темп стабильным: если устройство не успевает, снижаем целевой fps шагами (30->24->20), а когда нагоняет — поднимаем обратно
if(!eco&&frames%90==0){long win=lateFrames-prevLate;prevLate=lateFrames;double ratio=win/90.;
 auto step=chrono::microseconds(8333);auto lo=chrono::microseconds(33333),hi=chrono::microseconds(50000);
 if(ratio>.5&&period<hi)period+=step;else if(ratio<.1&&period>lo)period-=step;
 paceFPS=1e6/period.count();}
}}if(intervals.size()){sort(intervals.begin(),intervals.end());fprintf(stderr,"interval ms p50 %.2f p95 %.2f p99 %.2f ANSI/frame %.1f\n",intervals[intervals.size()/2],intervals[intervals.size()*95/100],intervals[intervals.size()*99/100],double(cmds)/intervals.size());}elapsedMS=chrono::duration<double,milli>(Clock::now()-begin).count();printf("\033[0m\033[?1006l\033[?1000l\033[?25h\033[?1049l");fflush(stdout);fcntl(1,F_SETFL,flags);if(!test)tcsetattr(0,TCSANOW,&old);}
