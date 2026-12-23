vector<char> edges;
#include <cstdlib>
#include <atomic>
#include <unistd.h>
int rgb(int r,int g,int b){return 0x1000000|(min(255,r)<<16)|(min(255,g)<<8)|min(255,b);}
int thr=0;long benchN=0;double benchBytes=0,benchPresent=0,benchFrame=0;

#include <condition_variable>
#include <mutex>
double sleepMS=0;long lateFrames=0;double writeMS=0,waitMS=0,elapsedMS=0,paceFPS=30;
string packet;
struct FrameWriter {
 mutex m; condition_variable cv; bool busy=false,done=false; atomic<bool> failed{false};
 string data; thread worker; bool sync=getenv("RACE_SYNC")!=nullptr;
 void send(const string& a){auto start=chrono::steady_clock::now();
 size_t off=0;while(off<a.size()){ssize_t n=::write(1,a.data()+off,a.size()-off);if(n<0&&errno==EINTR)continue;if(n<0&&(errno==EAGAIN||errno==EWOULDBLOCK)&&!stop){pollfd p{1,POLLOUT,0};if(poll(&p,1,500)>0)continue;}if(n<=0){failed=true;break;}off+=size_t(n);}
 writeMS+=chrono::duration<double,milli>(chrono::steady_clock::now()-start).count();}
 void loop(){unique_lock<mutex> l(m);for(;;){cv.wait(l,[&]{return busy||done;});if(!busy)return;l.unlock();send(data);l.lock();busy=false;cv.notify_one();}}
 bool submit(){benchBytes+=packet.size();if(sync){send(packet);return !failed;}
 if(!worker.joinable())worker=thread(&FrameWriter::loop,this);
 auto t=chrono::steady_clock::now();unique_lock<mutex> l(m);cv.wait(l,[&]{return !busy;});waitMS+=chrono::duration<double,milli>(chrono::steady_clock::now()-t).count();if(failed)return false;data.swap(packet);busy=true;cv.notify_one();return true;}
 ~FrameWriter(){if(worker.joinable()){{lock_guard<mutex> l(m);done=true;}cv.notify_one();worker.join();}}
};
int palette(int r,int g,int b){
 static int table[4096],tag[4096];int t=rgb(r,g,b); int k=(r>>4)*256+(g>>4)*16+(b>>4);
 if(tag[k]==t&&table[k])return table[k];
 tag[k]=t;auto q=[](int x){return x<48?0:max(1,min(5,(x-35)/40));};
 auto val=[](int i){return i?55+40*i:0;};
 int a=q(r),d=q(g),e=q(b),j=clamp(((r+2*g+b)/4-3)/10,0,23),l=8+j*10;
 auto sq=[](int x){return x*x;};
 return table[k]=(sq(r-l)+2*sq(g-l)+sq(b-l)<sq(r-val(a))+2*sq(g-val(d))+sq(b-val(e))?232+j:16+36*a+6*d+e);
}
void present(){auto bt0=chrono::steady_clock::now();static bool getenvRGB=getenv("RACE_RGB")!=nullptr;static vector<char> prior;static vector<int> prev;static bool rr;static int W,H0;static string out;out.clear();if(W!=w||H0!=h||rr!=rot){rr=rot;W=w;H0=h;prior.assign(w*h,0);prev.assign(w*h,-1);out="\033[2J";}static bool compact=!getenvRGB&&!getenv("RACE_TRUE"); int active=-1; int last=-1;char buf[64];for(int y=0;y<h;y++){int end=-10;for(int x=0;x<w;x++){int k=y*w+x,c=C[k];int key=c;int n=c%16,g=c/16;if(c<64)c=g==3?rgb(140+8*n,27,22):g==2?rgb(17*n,15*n,10*n):g==1?rgb(7*n,14*n,12*n):rgb(13*n,15*n,18*n);int r=c>>16&255,v=c>>8&255,b=c&255;if(g>=4)n=min(15,(r+2*v+b)/56);static int lut[256];static bool ready=false;if(!ready){for(int i=0;i<256;i++)lut[i]=min(255,int(280.5*pow(i/255.,1/1.1)+.5));ready=true;}
 if(!(r>v*1.6&&r>b*1.6)){r=lut[r];v=lut[v];b=lut[b];n=min(15,(r+2*v+b)/56);}{int l=(r+2*v+b)>>2;r=clamp(l+(r-l)*7/5,0,255);v=clamp(l+(v-l)*7/5,0,255);b=clamp(l+(b-l)*7/5,0,255);if(n>0&&n<9)n++;}static int mask=getenv("RACE_RGB")?255:240;int col=rgb(r&mask,v&mask,b&mask);if(!n)col=0;key=(col<<4)|n;
 if(prior[k]!=edges[k])prev[k]=-1;if(prev[k]==key)continue;
 if(!edges[k]&&C[k]>=64&&thr>0&&prev[k]>=0&&(prev[k]&15)==n){int pc=prev[k]>>4;if(abs((pc>>16&255)-(col>>16&255))+abs((pc>>8&255)-(col>>8&255))+abs((pc&255)-(col&255))<=thr)continue;}
 if(!edges[k]&&C[k]>=64&&n&&thr>0&&last>0&&abs((last>>16&255)-(col>>16&255))+abs((last>>8&255)-(col>>8&255))+abs((last&255)-(col&255))<=thr){col=last;key=(col<<4)|n;}
 if(prior[k]!=edges[k])prev[k]=-1;if(prev[k]==key)continue; if(!edges[k]&&compact&&n&&prev[k]>=0&&(prev[k]&15)==n){int pc=prev[k]>>4;if(palette(pc>>16&255,pc>>8&255,pc&255)==palette(col>>16&255,col>>8&255,col&255)){prev[k]=key;continue;}} prior[k]=edges[k];prev[k]=key;
 if(x!=end){
 if(end>=0&&x-end<=(x-end==1?3:4)&&last==col){
 bool same=true;for(int j=end;j<x;j++)same&=(!(prev[y*w+j]&15)||(prev[y*w+j]>>4)==col);
 if(same){for(int j=end;j<x;j++)out+=edges[y*w+j]?edges[y*w+j]:" .,:;~+ioxzO8%#@"[prev[y*w+j]&15];end=x;}}
 if(x!=end){out+="\033[";if(end>=0){if(x-end>1)out+=to_string(x-end);out+='C';}else{out+=to_string(y+1);out+=';';out+=to_string(x+1);out+='H';}}}
 end=x+1;
 if(n&&last!=col){
 if(compact){int id=palette(r&mask,v&mask,b&mask);static string esc[256];
 if(id!=active){if(esc[id].empty())esc[id]="\033[38;5;"+to_string(id)+"m";out+=esc[id];active=id;}}
 else {static string colors[4096];int idx=(r>>4)*256+(v>>4)*16+(b>>4);if(getenvRGB||colors[idx].empty()){snprintf(buf,64,"\033[38;2;%d;%d;%dm",r&mask,v&mask,b&mask);if(!getenvRGB)colors[idx]=buf;}if(getenvRGB)out+=buf;else out+=colors[idx];}last=col;}out+=edges[k]?edges[k]:" .,:;~+ioxzO8%#@"[n];}}
 packet.swap(out);benchPresent+=chrono::duration<double,milli>(chrono::steady_clock::now()-bt0).count();}
