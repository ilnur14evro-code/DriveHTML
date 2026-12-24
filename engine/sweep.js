const [spawnX,spawnZ,solids]=WORLD_DATA;
const bins=new Map();
for(const obj of solids){
 const key=Math.floor(obj[0]/16)*128+Math.floor(obj[1]/16);
 if(!bins.has(key))bins.set(key,[]);
 bins.get(key).push(obj);
}
let aligned=false;
function sweep(state,i,x,z){
 if(!aligned)return;
 const dx=state[i]-x,dz=state[i+1]-z,len=dx*dx+dz*dz;
 if(len<1e-16)return;
 const a=state[i+2],sn=Math.sin(a),cs=Math.cos(a);
 let time=1,nx=0,nz=0;
 const bx=Math.floor(x/16),bz=Math.floor(z/16);
 for(let ix=bx-1;ix<=bx+1;ix++)for(let iz=bz-1;iz<=bz+1;iz++){
  const group=bins.get(ix*128+iz);
  if(!group)continue;
  for(const o of group)for(let j=-1;j<=1;j++){
   const rx=x+sn*j*1.36-o[0],rz=z+cs*j*1.36-o[1];
   if(o[4]===2){
    const w=o[2]+1,h=o[3]+1;
    if((!dx&&Math.abs(rx)>w)||(!dz&&Math.abs(rz)>h))continue;
    const tx=dx?(-Math.sign(dx)*w-rx)/dx:-Infinity;
    const tz=dz?(-Math.sign(dz)*h-rz)/dz:-Infinity;
    const end=Math.min(dx?(Math.sign(dx)*w-rx)/dx:Infinity,dz?(Math.sign(dz)*h-rz)/dz:Infinity);
    const t=Math.max(tx,tz);
    if(t>=0&&t<=end&&t<time){
     time=t;nx=tx>=tz?-Math.sign(dx):0;nz=tx>=tz?0:-Math.sign(dz);
    }
   }else{
    const r=1+o[2],dot=rx*dx+rz*dz;
    const disc=dot*dot-len*(rx*rx+rz*rz-r*r);
    if(dot>=0||disc<0)continue;
    const t=Math.max(0,(-dot-Math.sqrt(disc))/len);
    if(t>=time)continue;
    const l=Math.hypot(rx+t*dx,rz+t*dz);
    if(l<1e-9)continue;
    time=t;nx=(rx+t*dx)/l;nz=(rz+t*dz)/l;
   }
  }
 }
 if(time<1){
  state[i]=x+time*dx+nx*.0001;state[i+1]=z+time*dz+nz*.0001;
  vehicle.impact(nx*sn+nz*cs,nx*cs-nz*sn);
 }
}
