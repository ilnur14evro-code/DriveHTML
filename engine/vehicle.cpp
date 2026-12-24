extern "C" double atan2(double,double);
extern "C" double sin(double);
extern "C" double cos(double);
struct Spring {
 double z,dz;
 double reaction(double target){
  constexpr double k=34000,b=3600;
  dz+=(target-k*z-b*dz)/(360*120);
  z+=dz/120;
  return k*z+b*dz;
 }
};
static Spring corners[4];
static double lateral,rate,transfer,prevSpeed,ax,loads[4];
static bool initialized;
static double limit(double x,double m){return x>m?m:x< -m?-m:x;}
extern "C" void resetVehicle(){lateral=rate=transfer=ax=0;initialized=false;for(auto &spring:corners){spring.z=spring.dz=0;}}
extern "C" double sideSpeed(){return lateral;}
extern "C" double advance(double speed,double steer,int hand){
 constexpr double dt=1./120,mass=1450,L=2.68;
 double magnitude=__builtin_fabs(speed);
 double delta=.56*steer/(1+.0022*speed*speed);
 if(initialized) ax+=.12*(limit((speed-prevSpeed)/dt,12)-ax);
 initialized=true;prevSpeed=speed;
 double fy=0,moment=0;
 const double pitchLoad=mass*ax*.49/L;
 const double aero=.32*speed*speed;
 double total=0;
 for(int n=0;n<4;n++){
  double fraction=n<2?1.48/L:1.2/L;
  double target=(n<2?-pitchLoad:pitchLoad)*.5+(n%2?-1:1)*transfer*fraction+aero*.25;
  double force=mass*9.81*.5*fraction+corners[n].reaction(target);
  loads[n]=force>0?force:0;
  total+=loads[n];
 }
 for(int axle=0;axle<2;axle++){
  double x=axle?-1.48:1.2;
  for(int s=-1;s<=1;s+=2){
   double y=s*.79;
   double d=axle?0:atan2(L*sin(delta),L*cos(delta)-y*sin(delta));
   double u=speed-y*rate,v=lateral+x*rate;
   double a=atan2(u*sin(d)-v*cos(d),__builtin_fabs(u*cos(d)+v*sin(d))+2);
   int n=axle*2+(s>0);
   double load=loads[n]*(mass*9.81+aero)/(total+1e-8);
   double usage=limit(ax/(9.81*.98),.99);
   double budget=__builtin_sqrt(1-usage*usage);
   double slip=9.8*a;
   double curve=sin(1.38*atan2(slip-.32*(slip-atan2(slip,1)),1));
   double force=load*(axle&&hand?.38:.98)*curve*budget;
   fy+=force*cos(d);
   moment+=force*(x*cos(d)+y*sin(d));
  }
 }
 transfer+=((fy>19000?5900.:fy< -19000?-5900.:fy*.49/1.58)-transfer)*.12;
 lateral+=(fy/mass-speed*rate-.003*lateral*__builtin_fabs(lateral))*dt;
 rate+=moment/2450*dt;
 if(magnitude<1){rate*=.85;lateral*=.85;}
 return rate;
}
