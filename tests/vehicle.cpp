#include "engine/vehicle.cpp"
#include <cassert>
int main(){
 for(double v=30;v<=90;v+=30){
 double last=0;
 for(int sign=-1;sign<=1;sign+=2){
 resetVehicle();double r=0;
 for(int i=0;i<120;i++)r=advance(v/3.6,.25*sign,0);
 assert(r*sign>0 && r*sign<2);
 if(sign==1)assert(__builtin_fabs(last+r)<1e-8);
 last=r;
 }}
 resetVehicle();assert(advance(-5,.3,0)<0);
 resetVehicle();
 for(int i=0;i<3600;i++){
  double speed=i<1200?i*.02:i<2400?24:24-(i-2400)*.02;
  double r=advance(speed,((i/180)%2?1:-1)*.4,i%600<36);
  assert(__builtin_isfinite(r)&&__builtin_isfinite(sideSpeed()));
  for(double f:loads)assert(f>=0&&f<20000);
 }
 resetVehicle();
 for(int i=0;i<120;i++)advance(10+i*.04,0,0);
 assert(loads[0]<1450*9.81*.5*1.48/2.68);
 assert(loads[2]>1450*9.81*.5*1.2/2.68);
 assert(sideSpeed()==0);
 resetVehicle();
 for(int i=0;i<720;i++)integrate(0,4);
 assert(velocity()>15&&transmission()>1);
 for(int i=0;i<1200;i++)integrate(0,8);
 assert(velocity()< -1);
 resetVehicle();assert(velocity()==0);
 longitudinal=20;impact(-1,0);assert(velocity()<0);
 double after=velocity();impact(-1,0);assert(velocity()==after);
 surface(10,0,0,7);assert(grade>.2);
 surface(10,0,1.57079632679,0);assert(absd(grade)<1e-8);
 resetVehicle();lateral=-10;contactImpulse(0,1,1.36);
 assert(rate>0&&lateral>-10);
 resetVehicle();longitudinal=-10;lateral=4;contactImpulse(1,0,0);
 assert(longitudinal>0&&lateral<4);
}
