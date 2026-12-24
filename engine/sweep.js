const [spawnX,spawnZ,solids]=WORLD_DATA;
const bins=new Map();
for(const obj of solids){
 const key=Math.floor(obj[0]/16)*128+Math.floor(obj[1]/16);
 if(!bins.has(key))bins.set(key,[]);
 bins.get(key).push(obj);
}
let aligned=false;
function sweep(state,i,x,z,rotation){
 const angle=state[i+2];
 state[i+2]+=rotation;
 if(!aligned)return;
 const dx=state[i]-x,dz=state[i+1]-z;
 const count=Math.max(1,Math.ceil(Math.abs(rotation)/.025),Math.ceil(Math.hypot(dx,dz)/3));
 let px=x,pz=z;
 for(let step=0;step<count;step++){
  const a=angle+rotation*step/count,b=a+rotation/count;
  const sa=Math.sin(a),ca=Math.cos(a),sb=Math.sin(b),cb=Math.cos(b);
  let stop=1,nx=0,nz=0,push=0,arm=0;
  const bx=Math.floor(px/16),bz=Math.floor(pz/16);
  for(let ix=bx-1;ix<=bx+1;ix++)for(let iz=bz-1;iz<=bz+1;iz++){
   const group=bins.get(ix*128+iz);
   if(!group)continue;
   for(const o of group)for(let j=-1;j<=1;j++){
    const offset=j*1.36;
    const rx=px+sa*offset-o[0],rz=pz+ca*offset-o[1];
    const ux=dx/count+(sb-sa)*offset,uz=dz/count+(cb-ca)*offset;
    let t=0,hx=0,hz=0,depth=0;
    if(o[4]===2){
     const w=o[2]+1,h=o[3]+1;
     const ex=w-Math.abs(rx),ez=h-Math.abs(rz);
     if(ex>0&&ez>0){
      depth=Math.min(ex,ez);
      if(ex<=ez)hx=rx<0?-1:1;else hz=rz<0?-1:1;
     }else{
      if((!ux&&ex<=0)||(!uz&&ez<=0))continue;
      const tx=ux?(-Math.sign(ux)*w-rx)/ux:-Infinity;
      const tz=uz?(-Math.sign(uz)*h-rz)/uz:-Infinity;
      t=Math.max(tx,tz);
      if(t<0||t>Math.min(ux?(Math.sign(ux)*w-rx)/ux:Infinity,uz?(Math.sign(uz)*h-rz)/uz:Infinity))continue;
      if(tx>=tz)hx=-Math.sign(ux);else hz=-Math.sign(uz);
     }
    }else{
     const r=1+o[2],q=rx*rx+rz*rz-r*r;
     if(q<0)depth=r-Math.hypot(rx,rz);
     else{
      const dot=rx*ux+rz*uz,len=ux*ux+uz*uz,disc=dot*dot-len*q;
      if(dot>=0||disc<0||!len)continue;
      t=(-dot-Math.sqrt(disc))/len;
     }
     if(t>stop)continue;
     const l=Math.hypot(rx+t*ux,rz+t*uz);
     hx=l?(rx+t*ux)/l:1;hz=l?(rz+t*uz)/l:0;
    }
    if(t<stop||(t===stop&&depth>push)){stop=t;arm=offset;push=depth;nx=hx;nz=hz;}
   }
  }
  px+=dx/count*stop;pz+=dz/count*stop;
  if(stop<1){
   const hit=a+(b-a)*stop,sh=Math.sin(hit),ch=Math.cos(hit);
   state[i]=px+nx*(push+.0001);state[i+1]=pz+nz*(push+.0001);
   state[i+2]=hit;
   vehicle.contactImpulse(nx*sh+nz*ch,nx*ch-nz*sh,arm);
   return;
  }
 }
}
