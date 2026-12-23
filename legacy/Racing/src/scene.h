double visibility(double x,double z,double p,double s,double height){
 double u=p-x,v=s-z,len=u*u+v*v;if(len<.01)return 1;double shade=1;
 local((x+p)/2,(s+z)/2,max(abs(u),abs(v))*.5+8,[&](int i){auto&o=objects[i];if(o.kind!=0&&o.kind!=2)return;double a=o.x-x,b=o.z-z,t=clamp((a*u+b*v)/len,0.,1.),dx=a-u*t,dz=b-v*t,y=hill(z)+height+(hill(s)-hill(z)-height)*t-hill(o.z);if(y>o.t)return;if(o.kind==2){if(abs(dx)<o.r&&abs(dz)<o.rz)shade=.04;}else if(dx*dx+dz*dz<.08)shade=min(shade,.09);else if(y>.23*o.t&&dx*dx+dz*dz<3.6)shade=min(shade,.45);});
 return shade;
}
double lampRaw(double p,double s){double wm=0;local(p,s,11,[&](int i){if(objects[i].kind!=1)return;const Obj&o=objects[i];double dx=p-o.x,dz=s-o.z,d2=dx*dx+dz*dz;if(d2>115)return;wm+=57*(1-d2/115)*visibility(o.x,o.z,p,s,6);});return wm;}
double lampLight(double p,double s){struct Entry{int x=99999,z=99999;double v;};static thread_local Entry cache[16384];int x=floor(p*4),z=floor(s*4);auto&e=cache[hh(x,z)&16383];if(e.x!=x||e.z!=z)e={x,z,lampRaw((x+.5)*.25,(z+.5)*.25)};return e.v;}
void buildNear(){visible.clear();nearL.clear();local(X,S,175,[](int i){visible.push_back(i);if(objects[i].kind==1)nearL.push_back(i);});}
#include <functional>
struct Workers{mutex m;condition_variable cv;int epoch=0,left=0;bool end=false;function<void()> job;vector<thread> ts;Workers(int n){while(--n)ts.emplace_back([this]{unique_lock<mutex> l(m);int seen=0;while(true){cv.wait(l,[&]{return end||seen!=epoch;});if(end)return;seen=epoch;l.unlock();job();l.lock();if(!--left)cv.notify_all();}});}template<class F>void run(F fn){unique_lock<mutex> l(m);job=fn;left=ts.size();epoch++;cv.notify_all();l.unlock();fn();l.lock();cv.wait(l,[&]{return !left;});job=nullptr;}~Workers(){{lock_guard<mutex> l(m);end=true;}cv.notify_all();for(auto&t:ts)t.join();}};
#include <atomic>
#include <thread>
int threadsN(){static int n=0;if(!n){const char*e=getenv("RACE_THREADS");n=clamp(e?atoi(e):int(thread::hardware_concurrency()),1,4);}return n;}
double wetness(double p,double s,double z){double c=2.85/sqrt(8.12+z*z),t=1-c,t2=t*t,fr=.04+.96*t2*t2*t;
 double a=sin(p*.55+2*sin(s*.17))*sin(s*.31+1.3*sin(p*.4)),pd=clamp((a-.15)*2.2,0.,1.);return min(1.,fr*(a<-.55?0:.26+.74*pd)*1.35);}
inline void addc(int k,int r,int g,int b){int c=C[k];if(c<64){int n=c%16,q=c/16;r+=q==3?140+8*n:q==2?17*n:q==1?7*n:13*n;g+=q==3?27:q==2?15*n:q==1?14*n:15*n;b+=q==3?22:q==2?10*n:q==1?12*n:18*n;}else{r+=c>>16&255;g+=c>>8&255;b+=c&255;}C[k]=rgb(r,g,b);}
void reflect(const double*heights,double cameraY){
 static int fx=getenv("RACE_FX")?atoi(getenv("RACE_FX")):1;if(!fx||(lod>=2&&!getenv("RACE_FX")))return;
 double cA=cos(A),sA=sin(A);
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){int k=y*w+x;if(G[k]==1||G[k]==2)continue;
  double yb=H;if(Z[k]>0){double zz=1/Z[k],u=(x-w*.5)/f,q=271+2*zz*(cA-u*sA),gh=0;if(q>=0&&q<542){int i=int(q);gh=heights[i]+(q-i)*(heights[i+1]-heights[i]);}yb=H+aspect*f*(cameraY-gh)/zz;}
  if(y>=yb)continue;int d=int(2*yb-y+.5);if(d<=y||d>=h)continue;int kd=d*w+x;if(Z[k]>0&&Z[kd]<Z[k]*.96)continue;if(G[kd]!=1||RF[kd]<5)continue;
  int c=C[k],r,g,b;if(c<64){int n=c%16,q=c/16;r=q==3?140+8*n:q==2?17*n:q==1?7*n:13*n;g=q==3?27:q==2?15*n:q==1?14*n:15*n;b=q==3?22:q==2?10*n:q==1?12*n:18*n;}else{r=c>>16&255;g=c>>8&255;b=c&255;}
  int mx=max({r,g,b});if(mx<24)continue;bool glow=mx>=200;
  for(int j=0;j<(glow&&d<h*.8?4:1);j++){int kk=kd+j*w;if(d+j>=h||G[kk]!=1)break;double a=RF[kk]/255.*(glow?.95:.7)*(1-.27*j);addc(kk,int(r*a),int(g*a),int(b*a));
   if(glow)for(int sd:{-1,1})if(x+sd>=0&&x+sd<w&&G[kk+sd]==1)addc(kk+sd,int(r*a*.3),int(g*a*.3),int(b*a*.3));}}
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){int c=C[y*w+x],br=glowMask[y*w+x];if(!br)continue;int R=br==1?3:1,rx=int(ceil(R/aspect));
  for(int dy=-R;dy<=R;dy++)for(int dx=-rx;dx<=rx;dx++){int a=x+dx,b=y+dy;if(a<0||a>=w||b<0||b>=h||(!dx&&!dy))continue;int cc=C[b*w+a];if(cc==43||cc==60||cc==63)continue;
   double t=1-(dx*aspect*dx*aspect+dy*dy)/double(R*R);if(t<=0)continue;t*=t*(br==1?.6:.3);
   if(br==1)addc(b*w+a,int(255*t),int(190*t),int(110*t));else addc(b*w+a,int(255*t),int(30*t),int(20*t));}}}
void frame(bool brake){auto fT=chrono::steady_clock::now();thr=getenv("RACE_THR")?atoi(getenv("RACE_THR")):32+24*lod;static bool bench=[]{if(getenv("RACE_BENCH"))atexit([]{FILE*o=fopen("bench.txt","w");if(o&&benchN){fprintf(o,"frames %ld\ncalc+encode ms %.2f\nencode ms %.2f\noutput KB/frame %.1f\nlod %d threads %d\n",benchN,benchFrame/benchN,benchPresent/benchN,benchBytes/benchN/1024,lod,threadsN());fprintf(o,"wait ms %.3f\nwrite+flush ms %.3f\nloop FPS %.2f\n",waitMS/benchN,writeMS/benchN,1000*benchN/elapsedMS);fprintf(o,"sleep ms %.3f\nlate frames %ld\n",sleepMS/benchN,lateFrames);fprintf(o,"resolution %dx%d (rot %d)\npace target %.1f fps\n",w,h,rot,paceFPS);fclose(o);}});return true;}();(void)bench;buildNear();camRise=rise(S);f=min(w*.84,h*.80/aspect);f/=1+.07*km/198;H=h*.37;glowMask.assign(w*h,0);Z.assign(w*h,0);C.resize(w*h);G.assign(w*h,0);RF.assign(w*h,0);
 static vector<double> ridge,angle;ridge.resize(w);angle.resize(w);
 for(int x=0;x<w;x++){
 double a=A+atan((x-w*.5)/f);
 angle[x]=remainder(a-.19,6.283185);
 ridge[x]=.23+.1*sin(9*a)+.035*sin(34*a)+.012*sin(112*a);}
 double cameraY=2.85+rise(S);double heights[543];for(int i=0;i<543;i++)heights[i]=rise(S+(i-271)*.5);
static vector<int> sky;static double oldA=999,oldF;static int sw,sh;int rows=max(0,int(H-.25*f*aspect));
 static double asp;bool reuse=asp==aspect&&sw==w&&sh==h&&abs(oldA-A)<.002&&oldF==f;
 if(reuse)copy(sky.begin(),sky.end(),C.begin());else{asp=aspect;sw=w;sh=h;oldA=A;oldF=f;}
 double ca=cos(A),sa=sin(A);auto shadeRow=[&](int y){for(int x=0;x<w;x++){int k=y*w+x;
 double u=(x-w*.5)/f,b=(H-y)*1/aspect/f,m=y<=H?ridge[x]:0,l=y<=H?hypot(angle[x],b-.51):0;
int skyColor=5;if(y<=H){skyColor=b<m?(b>m*.81?10:4):l<.065?15:(hh(int(floor(angle[x]*180/PI_)),int(floor(b*150)))%521==1?13:int(1+5*exp(-b*3)+4*exp(-l*7)));if(y<rows){C[k]=skyColor;continue;}}
double vz=ca-u*sa,vx=sa+u*ca;double lo=0,z=1;
auto gap=[&](double t){double q=271+2*t*vz;if(q<0||q>=542)return cameraY+b*t-rise(S+t*vz);int i=int(q);return cameraY+b*t-heights[i]-(q-i)*(heights[i+1]-heights[i]);};
while(z<135&&gap(z)>0){lo=z;z=min(135.,z+min(4.,1+.3*z));}
if(gap(z)>0){C[k]=skyColor;continue;}for(int j=0;j<8-lod;j++){double mid=(lo+z)*.5;if(gap(mid)>0)lo=mid;else z=mid;}
Z[k]=1/z;double s=S+z*vz,p=X+z*vx,ar,lt=trk.latArc(p,s,ar),q=abs(lt);
double along=(p-px)*sin(yaw)+(s-pz)*cos(yaw),side=(p-px)*cos(yaw)-(s-pz)*sin(yaw);
double light=0;for(int d:{-1,1})if(along>2&&along<85){double t=(side-d*.72)/(.9+.21*along);light+=min(1.,(85-along)/25)*47*max(0.,1-t*t)/(1+.0009*along*along);}
light*=clamp(1.-(rise(s)-rise(pz))/max(3.,along)*2,.4,1.3);double warm=lampLight(p,s);if(light>4)light*=visibility(px+2*sin(yaw),pz+2*cos(yaw),p,s,.7);
double red=max(0.,1-((along+2)*(along+2)+side*side)/13)*(brake?155:68);
double ao=1-.56*max(0.,1-side*side/1.95-along*along/7),fog=min(.72,z*.005);
auto tone=[&](double v,double haze){v=(v*ao)*(1-fog)+haze*fog;return int(v>180?180+(v-180)*75/(v-105):v);};
int br,bg,bb;bool grass=q>5.3,mark=false;double near_=z<50?1:0;
if(q<4.3){int tx=int(hh(int(floor(p*3)),int(floor(s*3)))&7)-3;br=34+tx;bg=42+tx;bb=53+tx;
 double width=clamp(z/f*.32,.11,.32);if(abs(q-4)<width||(q<width*.82&&fmod(ar,9.)<4)){br=116;bg=124;bb=135;mark=true;}
 else if(ar<2.4&&q<3.9){bool wh=(int(floor(lt*1.2))+int(floor(ar*1.2)))&1;br=wh?200:24;bg=wh?205:27;bb=wh?210:34;mark=true;}}
else if(!grass){int tx=int(hh(int(floor(p*4)),int(floor(s*4)))&15)-8;br=74+tx;bg=68+tx;bb=58+tx;}
else{double pt=(hh(int(floor(p/9)),int(floor(s/9)))&255)/255.,bn=(hh(int(floor(p*2.2)),int(floor(s*2.2)))&255)/255.-.5;
 br=int(20+24*pt+bn*14*near_);bg=int(56+16*pt+bn*30*near_);bb=int(42-12*pt+bn*10*near_);}
C[k]=rgb(tone(br+light+warm,53)+int(red),tone(bg+light+.71*warm,69),tone(bb+light*.93+.36*warm,95));
G[k]=q<4.3?1:2;RF[k]=q<4.3?(unsigned char)(255*wetness(p,s,z)*(mark?.4:1)):0;}};
{static Workers pool(threadsN());atomic<int> next(reuse?rows:0);pool.run([&]{for(int j;(j=next.fetch_add(3))<h;)for(int i=j;i<min(j+3,h);i++)shadeRow(i);});}
if(!reuse)sky.assign(C.begin(),C.begin()+rows*w);
drawTrees();
city();
 for(int k=w+1;k<w*h-w-1;k++)if((C[k]==43||C[k]==46)&&k%w>0&&k%w<w-1)for(int d:{-1,1,-w,w})if(C[k+d]<9)C[k+d]=36;
 static vector<int> before;before=C;coupe(brake);edges.assign(w*h,0);
reflect(heights,cameraY);
static vector<int> raw;raw=C;hud();
static bool smooth=!getenv("RACE_PLAIN");
if(smooth){
static vector<int> tone;tone.resize(w*h);
for(int i=0;i<w*h;i++){int q=raw[i];tone[i]=q<64?(q&15)*15:((q>>16&255)+2*(q>>8&255)+(q&255))/4;}
for(int y=1;y<h-1;y++)for(int x=1;x<w-1;x++){
 int k=y*w+x,q=C[k];if(q!=raw[k]||tone[k]<31||(q>=48&&q<64)||(q>=64&&(q>>16&255)>2*(q>>8&255)))continue;
 int u=rot?w:1,v=rot?-1:w;
 bool body=before[k]!=q&&q<48;
 auto val=[&](int i){return body?(before[i]==raw[i]?0:65+tone[i]*3/4):tone[i];};
 int a=val(k-u-v),b=val(k+u-v),c=val(k-u+v),d=val(k+u+v),l=val(k-u),r=val(k+u),p=val(k-v),m=val(k+v),z=val(k);
 int dx=b+d-a-c+2*(r-l),dy=c+d-a-b+2*(m-p),X=abs(dx),Y=abs(dy);
 char ch=0;
 if(X+Y>(body?105:188)&&z>=min(l+r,p+m)/2+5){
 if(X>3*Y)ch=(l+r>2*(p+m)/3&&X<360)?':':(abs(a+b-c-d)<32&&p+m<z*3/2?(dx>0?'(':')'):'|');
 else if(Y>3*X)ch=(Y>470?'-':(dy>0?'_':39));
 else if(Y>2*X)ch=dy>0?',':'`';
 else ch=dx*dy>0?47:92;
 }else if(z>max(l,r)+36&&min(p,m)>z/2)ch='|';
 else if(z>max(p,m)+36&&min(l,r)>z/2)ch='-';
 else if(z>max(p,m)+30&&z>max(l,r)+30&&max(min(a,d),min(b,c))>z/2)ch=a+d>b+c?92:47;
 edges[rot?(w-1-x)*h+y:k]=ch;
}}
if(rot){static vector<int> out;out.resize(w*h);for(int y=0;y<h;y++)for(int x=0;x<w;x++)out[(w-1-x)*h+y]=C[y*w+x];C.swap(out);swap(w,h);}present();benchN++;benchFrame+=chrono::duration<double,milli>(chrono::steady_clock::now()-fT).count();}
