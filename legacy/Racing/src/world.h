#include <chrono>
double hill(double z){return 3*sin(z*.039)+1.4*sin(z*.073);}
double slope;
double rise(double z){return hill(z)-hill(pz)-slope*(z-pz);}
void moveCar(double dt,double &target,double &v){if(objects.empty())genWorld();acc=min(.125,acc+dt);constexpr double step=1./120;while(acc>=step){acc-=step;lapTime+=step;drive(step,target,v);double c=cos(yaw),s=sin(yaw);for(int repeat=0;repeat<2;repeat++)local(px,pz,12,[&](int i){auto&o=objects[i];if(o.kind>=3)return;double dx=px-o.x,dz=pz-o.z;if(abs(dx)>o.r+3||abs(dz)>o.rz+3)return;double best=100,nx=0,nz=0;auto axis=[&](double x,double z){double d=dx*x+dz*z,k=abs(x*c-z*s)+2.36*abs(x*s+z*c)+(o.kind==2?o.r*abs(x)+o.rz*abs(z):o.r)-abs(d);if(k<best){best=k;nx=d<0?-x:x;nz=d<0?-z:z;}};axis(c,-s);axis(s,c);if(o.kind==2){axis(1,0);axis(0,1);}else{double a=dx*c-dz*s,b=dx*s+dz*c;a-=clamp(a,-1.,1.);b-=clamp(b,-2.36,2.36);double l=hypot(a,b);if(l>1e-6)axis((a*c+b*s)/l,(b*c-a*s)/l);}if(best<=0)return;px+=nx*best;pz+=nz*best;double u=nx*s+nz*c,t=nx*c-nz*s,k=min(0.,v*u+sideV*t);v-=k*u;sideV-=k*t;target=v;rate*=.5;});px=clamp(px,-297.,297.);pz=clamp(pz,-297.,297.);double u=arcAt(px,pz),delta=remainder(u-lastU,trk.len);if(abs(lat(px,pz))>6)gate=1;else if(delta>0&&delta<2){if(gate<16&&lastU<gate*trk.len/16&&u>=gate*trk.len/16)gate++;else if(gate==16&&u<lastU){lap++;gate=1;lapTime=0;}}lastU=u;}
 X=px-6*sin(cam);S=pz-6*cos(cam);slope=.117*cos(.039*pz)+.1022*cos(.073*pz);}
int mapColor(double x,double z){static vector<unsigned char> map(640*640);int i=int(x+320),j=int(z+320);if(i<0||j<0||i>=640||j>=640)return 1;auto&v=map[i*640+j];if(!v){double q=abs(lat(i-319.5,j-319.5));v=q<3.6?10:q<4.8?15:1;local(x,z,9,[&](int k){auto&o=objects[k];if(o.kind==2&&abs(x-o.x)<o.r&&abs(z-o.z)<o.rz)v=45;});}return v;}
void hud(){using T=std::chrono::steady_clock;static auto start=T::now();static int count=0,fps=0;count++;double sec=std::chrono::duration<double>(T::now()-start).count();if(sec>.5){fps=int(count/sec+.5);count=0;start=T::now();}
 if(w<52||h<24)return;
 double zoom=overview?720:48+km*.26;double R=min(w*aspect*.115,h*.145),cs=cos(cam),sn=sin(cam);int rx=ceil(R/aspect),ry=ceil(R);
 auto dot=[](int x,int y,int c){if(x>=0&&x<w&&y>=0&&y<h)C[y*w+x]=c;};
 for(int j=-ry;j<=ry;j++)for(int i=-rx;i<=rx;i++){
 double u=i*aspect/R,v=-j/R,d=u*u+v*v;if(d>1)continue;
 double x=px+zoom*(cs*u+sn*v),z=pz+zoom*(cs*v-sn*u);
 dot(rx+2+i,ry+2+j,d>1-1.6*max(1.,aspect)/R?10:mapColor(x,z));}
 if(overview)for(int k=0;k<Track::N;k+=4){double x=trk.xx[k]-px,z=trk.zz[k]-pz;dot(rx+2+round((x*cs-z*sn)*R/zoom/aspect),ry+2-round((x*sn+z*cs)*R/zoom),13);}for(int id:visible)if(objects[id].kind==2){auto&o=objects[id];double x=o.x-px,z=o.z-pz;if(x*x+z*z<zoom*zoom)dot(rx+2+round((x*cs-z*sn)*R/zoom/aspect),ry+2-round((x*sn+z*cs)*R/zoom),45);}
 for(int g:{0,gate}){double x,z;trk.pt(trk.tAt(g*trk.len/16),0,x,z);x-=px;z-=pz;if(hypot(x,z)<zoom)dot(rx+2+round((x*cs-z*sn)*R/zoom/aspect),ry+2-round((x*sn+z*cs)*R/zoom),g?31:47);}for(int i=0;i<5;i++)dot(rx+2+round(i*sin(yaw-cam)/aspect),ry+2-round(i*cos(yaw-cam)),63);
 int font[]={31599,11415,29671,29647,23497,31183,31215,29257,31727,31695,074744,31716,31183};int sx=max(1,int(round(1/aspect))),sy=max(1,int(round(aspect)));
 auto printNum=[&](string str,int y,int col){int a=w-4*sx*int(str.size())-1;for(char c:str){int bits=font[c>='A'?10+c-'A':c-'0'];for(int j=0;j<5*sy;j++)for(int i=0;i<4*sx;i++)dot(a+i,y+j,i<3*sx&&(bits&(1<<(14-j/sy*3-i/sx)))?col:0);a+=4*sx;}};
 printNum("ABC"+to_string(fps),1,15);printNum(to_string(int(km+.5)),h-5*sy-2,46);}
