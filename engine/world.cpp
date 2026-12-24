#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <vector>
using namespace std;
#include "../legacy/Racing/src/track.h"
int main(){
 genWorld();
 printf("[%.12g,%.12g,[",startX(),startZ());
 bool comma=false;
 for(const auto &o:objects)if(o.kind<3){
  printf("%s[%.12g,%.12g,%.12g,%.12g,%d]",comma?",":"",o.x,o.z,o.r,o.rz,o.kind);
  comma=true;
 }
 puts("]]");
}
