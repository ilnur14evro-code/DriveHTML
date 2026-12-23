double lampLight(double,double);
// draw.h: деревья, трава, дома, фонари
inline int shade(const int*c,double k,double fg){k*=1-fg*.85;return rgb(int(c[0]*k+28*fg),int(c[1]*k+40*fg),int(c[2]*k+60*fg));}
static const int GR[4][3]={{22,72,48},{36,94,54},{54,110,40},{178,112,36}},BRN[3]={74,52,34},
 WALLC[6][3]={{204,188,150},{156,74,58},{134,138,144},{118,86,58},{172,188,206},{214,192,112}},
 ROOFC[6][3]={{132,52,40},{62,58,64},{84,88,96},{70,88,70},{58,78,118},{112,72,50}},
 DOORC[3]={70,45,30},TRIMC[3]={226,222,212},LITC[3]={255,208,120},DARKC[3]={30,40,60},TUFT[3][3]={{46,92,44},{62,104,40},{34,76,48}};
void drawTrees(){
 double sA=sin(A),cA=cos(A),lim=95-14*lod;
 for(int id:visible){const Obj&o=objects[id];if(o.kind==1||o.kind==2)continue;
  double dx=o.x-X,dz=o.z-S,depth=dx*sA+dz*cA,rng=o.kind==0?lim:(o.kind==3?42-8*lod:60);
  if(depth< -5||depth>rng)continue;double crown=o.kind==0?o.t*.34:1.5;
  if(abs(dx*cA-dz*sA)>depth*w/(2*f)+crown+1)continue;
  double y0=rise(o.z),fg=clamp(depth/125,0.,.78);
  auto V=[&](double ux,double vy,double uz)->P{return project(o.x+ux,y0+vy+(o.kind==2&&vy==0?min(-.08,rise(o.z+uz)-y0-.08):0),o.z+uz);};
  if(o.kind==4){tri(V(-.11,0,0),V(.11,0,0),V(0,1.1,0),10);tri(V(-.13,.77,0),V(.13,.77,0),V(0,1.02,0),o.style?62:47);continue;}
  if(o.kind==3){double hg=o.t,k=.7+.5*((o.seed%31)/31.);int c1=shade(TUFT[o.style%3],k,fg),c2=shade(TUFT[(o.style+1)%3],k*.8,fg);
   tri(V(-.22,0,0),V(.22,0,0),V(0,hg,0),c1);tri(V(0,0,-.22),V(0,0,.22),V(.06,hg*.85,0),c2);tri(V(-.15,0,-.15),V(.15,0,.15),V(-.05,hg*.7,.04),c1);continue;}
  double hs=.82+.004*lampLight(o.x,o.z)+.36*((o.seed%97)/97.),Ht=o.t,Rc=Ht*(.26+.1*((o.seed%53)/53.));const int*gc=GR[o.style&3];
  int trunk=shade(BRN,.9,fg);auto ring=[&](double yy,double R,int j)->P{double a=j*1.04719755;return V(R*cos(a),yy,R*sin(a));};
  static const double F[3]={1.,.7,.86};
  if(o.style<2){P tt=V(0,Ht*.32,0);for(int j=0;j<6;j++)tri(tt,ring(0,.24,j),ring(0,.24,j+1),trunk);
   int nl=depth>50?3:4;for(int l=4-nl;l<4;l++){double yb=Ht*(.14+.19*l),R=Rc*(1-.19*l);P top=V(0,yb+Ht*.38,0);for(int j=0;j<6;j++)tri(top,ring(yb,R,j),ring(yb,R,j+1),shade(gc,(.72+.09*l)*F[j%3]*hs,fg));}}
  else{P tt=V(0,Ht*.5,0);for(int j=0;j<6;j++)tri(tt,ring(0,.26,j),ring(0,.26,j+1),trunk);
   P apex=V(0,Ht,0),bot=V(0,Ht*.34,0);double ry=Ht*.64,R=Rc*1.3;for(int j=0;j<6;j++){tri(apex,ring(ry,R,j),ring(ry,R,j+1),shade(gc,.95*F[j%3]*hs,fg));tri(bot,ring(ry,R,j),ring(ry,R,j+1),shade(gc,.5*F[j%3]*hs,fg));}}
 }}
void drawHouse(const Obj&o,int idx){
 double sA=sin(A),cA=cos(A),dx=o.x-X,dz=o.z-S,depth=dx*sA+dz*cA,m=max(o.r,o.rz);
 if(depth< -m*1.5||depth>105||abs(dx*cA-dz*sA)>depth*w/(2*f)+m*1.6+4)return;
 double y0=rise(o.z),h=o.t,rx=o.r,rz=o.rz,fg=clamp(depth/125,0.,.78);
 auto V=[&](double ux,double vy,double uz)->P{return project(o.x+ux,y0+vy+(o.kind==2&&vy==0?min(-.08,rise(o.z+uz)-y0-.08):0),o.z+uz);};
 auto Q=[&](P a,P b,P c,P d,int cc){tri(a,b,c,cc);tri(a,c,d,cc);};
 const int*wc=WALLC[o.style%6],*rc=ROOFC[o.style%6];static const double FK[4]={.95,.58,.8,.68};
 bool detail=depth<80-20*lod,trim=depth<52-10*lod;int nf=max(1,int(h/3.2+.5));double fh=h/nf;
 for(int f4=0;f4<4;f4++){double W=f4<2?2*rz:2*rx,k=FK[f4]+.004*lampLight(o.x,o.z);
  auto FP=[&](double u,double y,double off)->P{switch(f4){case 0:return V(rx+off,y,u);case 1:return V(-rx-off,y,u);case 2:return V(u,y,rz+off);default:return V(u,y,-rz-off);}};
  Q(FP(-W/2,0,0),FP(W/2,0,0),FP(W/2,h,0),FP(-W/2,h,0),shade(wc,k,fg));
  if(!detail)continue;
  Q(FP(-W/2,0,.03),FP(W/2,0,.03),FP(W/2,.55,.03),FP(-W/2,.55,.03),shade(wc,k*.62,fg));
  for(int j=1;j<nf;j++)Q(FP(-W/2,j*fh-.12,.03),FP(W/2,j*fh-.12,.03),FP(W/2,j*fh+.12,.03),FP(-W/2,j*fh+.12,.03),shade(wc,k*.78,fg));
  int nc=max(1,int(W/3));double cw=W/nc;
  for(int j=0;j<nf;j++)for(int i=0;i<nc;i++){double uc=-W/2+(i+.5)*cw;
   if(j==0&&f4==o.seed%4&&i==nc/2){Q(FP(uc-.5,0,.05),FP(uc+.5,0,.05),FP(uc+.5,2.1,.05),FP(uc-.5,2.1,.05),shade(DOORC,k,fg));continue;}
   double yc=j*fh+fh*.58;
   if(trim)Q(FP(uc-.58,yc-.78,.04),FP(uc+.58,yc-.78,.04),FP(uc+.58,yc+.78,.04),FP(uc-.58,yc+.78,.04),shade(TRIMC,k,fg));
   bool lit=hh(o.seed+f4*7+j*13,i*31+idx)%100<46;int gcol=lit?shade(LITC,1.,fg*.7):shade(DARKC,k,fg);
   Q(FP(uc-.45,yc-.65,.07),FP(uc+.45,yc-.65,.07),FP(uc+.45,yc+.65,.07),FP(uc-.45,yc+.65,.07),gcol);}
 }
 if(o.style%6==2){Q(V(-rx,h+.05,-rz),V(rx,h+.05,-rz),V(rx,h+.05,rz),V(-rx,h+.05,rz),shade(rc,.9,fg));return;}
 double ov=.5,rh=min(rx,rz)*.8+.6,e=h-.2;
 auto E=[&](double sx,double sz)->P{return V(sx*(rx+ov),e,sz*(rz+ov));};
 if(rx>=rz){P R0=V(-(rx-rz),h+rh,0),R1=V((rx-rz),h+rh,0);
  Q(E(-1,1),E(1,1),R1,R0,shade(rc,.85,fg));Q(E(1,-1),E(-1,-1),R0,R1,shade(rc,.6,fg));tri(E(1,1),E(1,-1),R1,shade(rc,.95,fg));tri(E(-1,-1),E(-1,1),R0,shade(rc,.55,fg));}
 else{P R0=V(0,h+rh,-(rz-rx)),R1=V(0,h+rh,(rz-rx));
  Q(E(1,-1),E(1,1),R1,R0,shade(rc,.95,fg));Q(E(-1,1),E(-1,-1),R0,R1,shade(rc,.55,fg));tri(E(-1,1),E(1,1),R1,shade(rc,.85,fg));tri(E(1,-1),E(-1,-1),R0,shade(rc,.6,fg));}
}
void city(){int idx=0;for(int id:visible){const Obj&o=objects[id];idx++;if(o.kind==2){drawHouse(o,id);continue;}if(o.kind!=1)continue;
 double x=o.x,z=o.z,r=o.r,y=rise(z),t=y+o.t,depth=(x-X)*sin(A)+(z-S)*cos(A);
 if(depth<1||depth>120||abs((x-X)*cos(A)-(z-S)*sin(A))>depth*w/(2*f)+r*(2+w/f)+1)continue;
 for(int d:{-1,1})for(int axis:{0,1}){auto p=[&](double u,double v){return project(x+(axis?u:d*r),v,z+(axis?d*r:u));};auto quad=[&](double a,double b,double l,double m,int c){tri(p(a,l),p(b,l),p(b,m),c);tri(p(a,l),p(b,m),p(a,m),c);};quad(-r,r,y,t,axis?8:6);}
 P q=project(x,t,z);for(int i=-1;i<=1;i++){int a=int(q.x)+i,b=int(q.y);if(a>=0&&a<w&&b>=0&&b<h&&Z[b*w+a]<=q.z+.01)C[b*w+a]=43,glowMask[b*w+a]=1,Z[b*w+a]=q.z;}}}
