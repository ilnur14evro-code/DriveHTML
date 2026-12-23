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
}
