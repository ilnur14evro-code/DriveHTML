void coupe(bool brake){
 auto point=[](double x,double y,double z){y+=roll*x+pitch*z;return project(px+x*cos(yaw)+z*sin(yaw),y,pz+z*cos(yaw)-x*sin(yaw));};
 auto box=[&](double x,double y,double z,double r,double t,double l,int col,double taper=1.){
 P p[8];for(int i=0;i<8;i++)p[i]=point(x+(i&1?r:-r)*(i&2?taper:1),y+(i&2?t:0),z+(i&4?l:-l)*(i&2?taper:1));
 auto face=[&](int a,int b,int c,int d,int n){tri(p[a],p[b],p[c],n);tri(p[a],p[c],p[d],n);};
 face(0,1,3,2,col);face(4,5,7,6,col);face(0,4,6,2,col-1);face(1,5,7,3,col-1);face(2,3,7,6,min(col+2,col|15));};
 // R34-inspired silver body and twin blue stripes
 box(0,.19,0,.91,.64,2.29,10+int(2*abs(cos(yaw-cam+sin(px*.2)))),.96);
 box(0,.83,-.03,.82,.48,1.51,4,.72);
 box(0,1.31,-.03,.61,.05,.99,12);
 box(0,.32,-2.30,.84,.13,.025,4);
 box(0,.46,-2.31,.21,.13,.02,46);
 for(int s:{-1,1}){
 for(int j:{-1,1}){auto wheel=[&](int i,double r){return point(s*.97,.34+r*sin(i*PI_/8),j*1.33+r*cos(i*PI_/8));};for(int i=0;i<16;i++){tri(wheel(i,.34),wheel(i+1,.34),wheel(i,0),2);tri(wheel(i,.21),wheel(i+1,.21),wheel(i,0),i%2?9:5);}box(s*.85,.04,j*1.33,.105,.56,.27,2);}if(reverseGear)box(s*.36,.48,-2.36,.09,.07,.02,15);box(s*.53,.21,-2.31,.27,.09,.04,2);
 box(s*.14,1.365,-.03,.085,.01,.99,25);
 box(s*.14,.832,-1.91,.085,.01,.37,25);
 box(s*.14,.832,1.91,.085,.01,.37,25);
 box(s*.914,.39,0,.01,.08,.98,25);
 box(s*.95,.94,.67,.10,.08,.09,11);
 box(s*.62,.84,-2.02,.035,.23,.065,6);
 for(int j=0;j<2;j++){
 double x=s*(.705-.254*j),r=j?.097:.132;
 auto rim=[&](int i,double radius){double a=i*.523598776;return point(x+radius*cos(a),.652+radius*sin(a),-2.32);};
 for(int i=0;i<12;i++){
 P a=rim(i,r),b=rim(i+1,r),c=rim(i+1,r*.48),d=rim(i,r*.48);
 tri(a,b,c,brake?63:60);tri(a,c,d,brake?63:60);tri(c,d,point(x,.652,-2.32),52);
 }} }
 box(0,1.07,-2.02,.89,.042,.125,10);
}
