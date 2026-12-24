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
static double snapshot[4];
static double longitudinal,omega[4],shift;
static int gear;
static double absd(double x){return __builtin_fabs(x);}
extern "C" double velocity(){return longitudinal;}
extern "C" int transmission(){return gear+1;}
static int assists=7;
static double grade,road[4],grip[4]={1,1,1,1};
static double hillAt(double z){return 3*sin(z*.039)+1.4*sin(z*.073);}
extern "C" void surface(double x,double z,double yaw,int flags){
 assists=flags&7;
 if(flags&8){
  grade=0;
  for(int n=0;n<4;n++){road[n]=0;grip[n]=.97;}
  return;
 }
 double s=sin(yaw),c=cos(yaw);
 grade=(hillAt(z+.5)-hillAt(z-.5))*c;
 for(int n=0;n<4;n++){
  double a=n<2?1.2:-1.48,b=n%2?.79:-.79;
  double wx=x+a*s+b*c,wz=z+a*c-b*s;
  road[n]=34000*(hillAt(wz)-hillAt(z)-(wz-z)*(hillAt(z+.5)-hillAt(z-.5)));
  grip[n]=sin(wx*.55+2*sin(wz*.17))*sin(wz*.31+1.3*sin(wx*.4))>.35?.64:.97;
 }
}
extern "C" void contactImpulse(double f,double r,double arm){
 constexpr double m=1450,I=2450;
 double vn=f*longitudinal+r*(lateral+arm*rate);
 if(vn>=0)return;
 double lever=arm*r;
 double impulse=-1.08*vn/(1/m+lever*lever/I);
 longitudinal+=f*impulse/m;
 lateral+=r*impulse/m;
 rate+=lever*impulse/I;
 double tangent=-r*longitudinal+f*lateral+(arm*f-1)*rate;
 double leverT=arm*f-1;
 double friction=limit(-tangent/(1/m+leverT*leverT/I),.42*impulse);
 longitudinal-=r*friction/m;
 lateral+=f*friction/m;
 rate+=leverT*friction/I;
}
extern "C" void impact(double forward,double right){
 double vn=forward*longitudinal+right*lateral;
 if(vn>=0)return;
 longitudinal-=1.08*vn*forward;
 lateral-=1.08*vn*right;
 rate*=.5;
 for(auto &w:omega)w=longitudinal/.335;
}
static int pedals;
static double thrust;
static double drivetrain(double speed,int n,double contact,double load){
 constexpr double ratios[]={3.8,2.38,1.67,1.24,.98,.79};
 constexpr double radius=.335, inertia=1.65;
 bool gas=pedals&4,back=pedals&8,lock=n>=2&&(pedals&16);
 bool braking=(back&&speed>.12)||(gas&&speed<-.12)||(gas&&back);
 double ratio=(back?3.5:ratios[gear])*3.54;
 double rpm=absd(speed)*ratio*9.5493/radius;
 if(!n){
  if(shift>0)shift-=1./120;
  else if(back)gear=0;
  else if(rpm>6600&&gear<5){gear++;shift=.16;}
  else if(rpm<2550&&gear>0){gear--;shift=.12;}
 }
 double torque=490-0.000012*(rpm-4150)*(rpm-4150);
 if(rpm>7300||shift>0||braking||(!gas&&!back)||(back&&speed< -10))torque=0;
 double drive=torque*ratio*.89*(back?-1:1)*(n<2?.18:.32);
 double coupling=limit((snapshot[n^1]-snapshot[n])*8,135);
 double brake=braking?(n<2?1760:1120):0;
 double force=0;
 for(int j=0;j<8;j++){
  double slip=(omega[n]*radius-contact)/(absd(contact)+1.2);
  double traction=1/(1+12*(absd(slip)>.13?absd(slip)-.13:0));
  double pressure=(assists&1)&&slip*contact<0&&absd(slip)>.16&&absd(contact)>2?.23:1;
  double fx=.98*load*sin(1.55*atan2(12*slip,1));
  double w=omega[n]+(drive*((assists&2)?traction:1)+coupling-fx*radius)/(960*inertia);
  double reduction=(lock?3500:brake*pressure)/(960*inertia);
  omega[n]=w-limit(w,reduction);
  force+=fx*.125;
 }
 return force;
}
extern "C" void resetVehicle(){longitudinal=shift=gear=pedals=0;for(auto &w:omega)w=0;lateral=rate=transfer=ax=0;initialized=false;for(auto &spring:corners){spring.z=spring.dz=0;}}
extern "C" double sideSpeed(){return lateral;}
extern "C" double advance(double speed,double steer,int hand){
 constexpr double dt=1./120,mass=1450,L=2.68;
 double magnitude=__builtin_fabs(speed);
 double delta=.56*steer/(1+.0022*speed*speed);
 if(initialized) ax+=.12*(limit((speed-prevSpeed)/dt,12)-ax);
 initialized=true;prevSpeed=speed;
 double fy=0,moment=0;thrust=0;
 for(int j=0;j<4;j++)snapshot[j]=omega[j];
 const double pitchLoad=mass*ax*.49/L;
 const double aero=.32*speed*speed;
 double total=0;
 for(int n=0;n<4;n++){
  double fraction=n<2?1.48/L:1.2/L;
  double target=(n<2?-pitchLoad:pitchLoad)*.5+(n%2?-1:1)*transfer*fraction+aero*.25;
  double force=mass*9.81*.5*fraction+corners[n].reaction(target+road[n]);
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
   double fx=drivetrain(speed,n,u*cos(d)+v*sin(d),load*grip[n]);
   double usage=limit(fx/(.98*grip[n]*load+1e-8),1);
   double budget=__builtin_sqrt(1-usage*usage);
   double slip=9.8*a;
   double curve=sin(1.38*atan2(slip-.32*(slip-atan2(slip,1)),1));
   double force=load*grip[n]*(axle&&hand?.38:.98)*curve*budget;
   double forward=fx*cos(d)-force*sin(d),right=fx*sin(d)+force*cos(d);
   thrust+=forward;fy+=right;moment+=x*right-y*forward;
  }
 }
 transfer+=((fy>19000?5900.:fy< -19000?-5900.:fy*.49/1.58)-transfer)*.12;
 lateral+=(fy/mass-speed*rate-.003*lateral*__builtin_fabs(lateral))*dt;
 if((assists&4)&&!hand&&magnitude>4){
  double reference=limit(speed*sin(delta)/L,9.5/magnitude);
  double error=reference-rate;
  if(absd(error)>.08)moment+=limit(3200*error,1900);
 }
 rate+=moment/2450*dt;
 if(magnitude<3){
  double q=magnitude/3;
  double blend=q*q*(3-2*q);
  double slow=speed*sin(delta)/(L*cos(delta));
  rate=blend*rate+(1-blend)*slow;
  lateral=blend*lateral+(1-blend)*1.48*slow;
 }
 return rate;
}

extern "C" double integrate(double steer,int keys){
 pedals=keys;
 double yaw=advance(longitudinal,steer,keys&16);
 double drag=.43*longitudinal*absd(longitudinal);
 longitudinal+=((thrust-drag)/1450.+yaw*lateral-9.81*grade)/120;
 longitudinal-=limit(longitudinal,.014*9.81/120);
 if(absd(longitudinal)<.015&&!(keys&12)){
  longitudinal=0;
  for(auto &w:omega)w=0;
 }
 return yaw;
}
