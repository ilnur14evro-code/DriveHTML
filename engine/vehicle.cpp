extern "C" double atan2(double,double);
extern "C" double sin(double);
extern "C" double cos(double);
static double lateral,rate,transfer;
extern "C" void resetVehicle(){lateral=rate=transfer=0;}
extern "C" double sideSpeed(){return lateral;}
extern "C" double advance(double speed,double steer,int hand){
 constexpr double dt=1./120,mass=1450,L=2.68;
 double magnitude=__builtin_fabs(speed);
 double delta=.56*steer/(1+.0022*speed*speed);
 double fy=0,moment=0;
 for(int axle=0;axle<2;axle++){
  double x=axle?-1.48:1.2;
  for(int s=-1;s<=1;s+=2){
   double y=s*.79;
   double d=axle?0:atan2(L*sin(delta),L*cos(delta)-y*sin(delta));
   double u=speed-y*rate,v=lateral+x*rate;
   double a=atan2(u*sin(d)-v*cos(d),__builtin_fabs(u*cos(d)+v*sin(d))+2);
   double load=(mass*9.81*.5-s*transfer)*(axle?1.2:1.48)/L;
   double force=load*(axle&&hand?.38:.98)*sin(1.35*atan2(8*a,1));
   fy+=force*cos(d);
   moment+=force*(x*cos(d)+y*sin(d));
  }
 }
 transfer+=((fy>19000?5900.:fy< -19000?-5900.:fy*.49/1.58)-transfer)*.12;
 lateral+=(fy/mass-speed*rate)*dt;
 rate+=moment/2450*dt;
 if(magnitude<1){rate*=.85;lateral*=.85;}
 return rate;
}
