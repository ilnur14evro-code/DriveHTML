// track.h: замкнутая трасса, ограниченная карта (MAPH), статический мир (без бесконечной генерации)
const double PI_=3.14159265358979,MAPH=300;
inline unsigned hh(int a,int b){unsigned h=unsigned(a)*374761393u+unsigned(b)*668265263u;h=(h^(h>>13))*1274126177u;return h^(h>>16);}
struct Obj{double x,z,r,t;int kind;double rz;int style,seed;}; // kind: 0 дерево, 1 фонарь, 2 дом, 3 трава, 4 столбик
vector<Obj> objects;vector<int> nearL,nearT;int lap=1;double lastU=0;
bool extended=getenv("RACE_TRACK")&&atoi(getenv("RACE_TRACK"));
vector<int> cells[40][40],visible;int cellID(double a){return clamp(int((a+320)/16),0,39);}template<class F> void local(double x,double z,double r,F fn){for(int i=cellID(x-r);i<=cellID(x+r);i++)for(int j=cellID(z-r);j<=cellID(z+r);j++)for(int k:cells[i][j])fn(k);}
struct Track{
 static const int N=2048;double r[N+2],dr[N+2],u[N+2],len,th0;
 double xx[N+1],zz[N+1];vector<int> seg[80][80];static int bin(double x){return clamp(int((x+320)/8),0,79);}static double rad(double t){if(extended)return 197+37*cos(3*t)+17*sin(5*t)-29*pow(max(0.,cos(t-1)),24);return 170*(1+.15*sin(2*t+.5)+.05*sin(3*t+2));}
 static double drad(double t){if(extended)return (rad(t+.0001)-rad(t-.0001))*5000;return 170*(.3*cos(2*t+.5)+.15*cos(3*t+2));}
 Track(){th0=-PI_/2;for(int i=0;i<=N+1;i++){double t=th0+2*PI_*i/N;r[i]=rad(t);dr[i]=drad(t);}u[0]=0;for(int i=1;i<=N+1;i++)u[i]=u[i-1]+(hypot(r[i-1],dr[i-1])+hypot(r[i],dr[i]))*PI_/N;len=u[N];for(int i=0;i<=N;i++){pt(th0+2*PI_*i/N,0,xx[i],zz[i]);if(i)for(int a=bin(xx[i]-14);a<=bin(xx[i]+14);a++)for(int b=bin(zz[i]-14);b<=bin(zz[i]+14);b++)seg[a][b].push_back(i-1);}}
 double latArc(double p,double s,double&ar)const{auto& ids=seg[bin(p)][bin(s)];if(!ids.empty()){double best=1e12,sign=1;for(int i:ids){double x=p-xx[i],z=s-zz[i];double a=xx[i+1]-xx[i],b=zz[i+1]-zz[i],t=clamp((x*a+z*b)/(a*a+b*b),0.,1.);double d=(x-a*t)*(x-a*t)+(z-b*t)*(z-b*t);if(d<best){best=d;sign=x*b-z*a;ar=u[i]+t*(u[i+1]-u[i]);}}return copysign(sqrt(best),sign);}double rho=hypot(p,s),t=atan2(s,p)-th0;t-=2*PI_*floor(t/(2*PI_));double q=t/(2*PI_)*N;int i=min(int(q),N-1);double f=q-i;
  double R=r[i]+f*(r[i+1]-r[i]),D=dr[i]+f*(dr[i+1]-dr[i]);ar=u[i]+f*(u[i+1]-u[i]);double g=D/max(rho,1.);return (rho-R)/sqrt(1+g*g);}
 double tAt(double uu)const{uu-=len*floor(uu/len);int lo=0,hi=N;while(hi-lo>1){int m=(lo+hi)/2;if(u[m]<=uu)lo=m;else hi=m;}double f=(uu-u[lo])/max(1e-9,u[lo+1]-u[lo]);return th0+2*PI_*(lo+f)/N;}
 void pt(double t,double off,double&x,double&z,double*yaw=nullptr)const{double R=rad(t),D=drad(t),c=cos(t),s=sin(t),tx=D*c-R*s,tz=D*s+R*c,l=hypot(tx,tz);x=R*c+off*tz/l;z=R*s-off*tx/l;if(yaw)*yaw=atan2(tx,tz);}
};
Track trk;
inline double lat(double p,double s){double a;return trk.latArc(p,s,a);}
inline double arcAt(double p,double s){double a;trk.latArc(p,s,a);return a;}
inline double startX(){double x,z;trk.pt(trk.tAt(8),1.6,x,z);return x;}
inline double startZ(){double x,z;trk.pt(trk.tAt(8),1.6,x,z);return z;}
inline double startYaw(){double x,z,y;trk.pt(trk.tAt(8),1.6,x,z,&y);return y;}
void genWorld(){
 objects.clear();unsigned long long sd=20240617ULL;auto rnd=[&]{sd=sd*6364136223846793005ULL+1442695040888963407ULL;return double(sd>>33)/2147483648.;};
 auto add=[&](double x,double z,double r,double t,int k,double rz,int st){cells[cellID(x)][cellID(z)].push_back(objects.size());objects.push_back({x,z,r,t,k,rz,st,int(rnd()*1e6)});};
 auto inHouse=[&](double x,double z,double pad){for(auto&o:objects)if(o.kind==2&&abs(o.x-x)<o.r+pad&&abs(o.z-z)<o.rz+pad)return true;return false;};
 double x,z;int ln=0;
 for(double uu=10;uu<trk.len-8;uu+=26,ln++){trk.pt(trk.tAt(uu),(ln&1?-5.4:5.4),x,z);add(x,z,.17,6,1,.17,0);}
 for(double uu=0;uu<trk.len;uu+=16)for(int sg=0;sg<2;sg++){trk.pt(trk.tAt(uu),sg?-4.55:4.55,x,z);add(x,z,.12,1.1,4,.12,sg);}
 for(double uu=22;uu<trk.len-14;uu+=24+rnd()*14)for(int sg=-1;sg<=1;sg+=2){if(rnd()<.28)continue;
  double rx=3.2+rnd()*4.6,rz=3.2+rnd()*4.6,m=max(rx,rz);trk.pt(trk.tAt(uu+rnd()*6),sg*(15+m+rnd()*24),x,z);
  if(abs(x)>MAPH-30||abs(z)>MAPH-30||inHouse(x,z,m+1)||abs(lat(x,z))<hypot(rx,rz)+7||(extended&&z>100))continue;int nf=rnd()<.2?1:2+int(rnd()*3);add(x,z,rx,nf*3.2+.4,2,rz,int(rnd()*6));}
 auto tree=[&](double x,double z,double hs){if(abs(x)>MAPH-1||abs(z)>MAPH-1||inHouse(x,z,2.5)||abs(lat(x,z))<5.6)return;int st=int(rnd()*4);add(x,z,.3,(4.5+rnd()*5.5)*hs,0,.3,st);};
 for(double uu=0;uu<trk.len;uu+=3.2)for(int sg=-1;sg<=1;sg+=2)for(int n=0;n<2;n++){trk.pt(trk.tAt(uu+rnd()*3),sg*(6.8+pow(rnd(),1.7)*48),x,z);tree(x,z,1);}
 for(int i=0;i<500;i++){x=(rnd()*2-1)*(MAPH-10);z=(rnd()*2-1)*(MAPH-10);if(abs(lat(x,z))>11)tree(x,z,1);}
 for(double e=-MAPH+4;e<=MAPH-4;e+=4.5){tree(e,-MAPH+3,1.5);tree(e,MAPH-3,1.5);tree(-MAPH+3,e,1.5);tree(MAPH-3,e,1.5);}
 for(double uu=0;uu<trk.len;uu+=1.6)for(int sg=-1;sg<=1;sg+=2){if(rnd()<.45)continue;trk.pt(trk.tAt(uu+rnd()),sg*(5+rnd()*11),x,z);if(!inHouse(x,z,1))add(x,z,0,.45+rnd()*.7,3,0,int(rnd()*3));}
}
