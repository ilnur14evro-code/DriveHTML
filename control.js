const vehicle=new WebAssembly.Instance(new WebAssembly.Module(Uint8Array.from(atob("VEHICLE_BYTES"),x=>x.charCodeAt(0))),{env:Math}).exports;
let lag=0,turn=0,ready=false;
const controls=new Float64Array(2);
let cachedState;
const steerGain=1-Math.exp(-18/120);
const releaseGain=1-Math.exp(-24/120);
const yawGain=1-Math.exp(-23/120);
const previousPose=new Float64Array(4),currentPose=new Float64Array(4);
function run(w,h,k,dt){
 if(cachedState?.buffer!==E.memory.buffer) cachedState=new Float64Array(E.memory.buffer);
 const m=cachedState,i=4022454;
 if(dt>.3){controls[0]=0;turn=lag=0;dt=0;}
 dt=Number.isFinite(dt)?Math.max(0,Math.min(dt,.1)):0;
 if(!ready||k&32){vehicle.resetVehicle();ready=true;controls.fill(0);turn=lag=0;const frame=E.tick(w,h,k&32,0);for(let j=0;j<4;j++)previousPose[j]=m[i+j];aligned=Math.hypot(m[i]-spawnX,m[i+1]-spawnZ)<.1;return frame}
 const u=((k>>1)&1)-(k&1),step=1/120;
 controls[0]+=dt;
 while(controls[0]+1e-12>=step){
  controls[0]-=step;
  for(let j=0;j<4;j++)previousPose[j]=m[i+j];
  turn+=(u-turn)*(u?steerGain:releaseGain);
  vehicle.surface(m[i],m[i+1],m[i+2],(assistABS.checked?1:0)|(assistTCS.checked?2:0)|(assistESP.checked?4:0));
  controls[1]=vehicle.integrate(turn*sens.value/100,k);
  const v=vehicle.velocity();
  const oldX=m[i],oldZ=m[i+1];
  m[i]+=v*step*Math.sin(m[i+2]);m[i+1]+=v*step*Math.cos(m[i+2]);
  const slip=vehicle.sideSpeed()*step;
  m[i]+=slip*Math.cos(m[i+2]);
  m[i+1]-=slip*Math.sin(m[i+2]);
  sweep(m,i,oldX,oldZ,controls[1]*step);
  for(let axis=0;axis<2;axis++){
   if(Math.abs(m[i+axis])<=297)continue;
   const normal=-Math.sign(m[i+axis]),angle=m[i+2];
   m[i+axis]=-297*normal;
   vehicle.impact(normal*(axis?Math.cos(angle):Math.sin(angle)),normal*(axis?-Math.sin(angle):Math.cos(angle)));
  }
  m[4000175]=vehicle.velocity()*3.6;

  const target=m[i+2]+(turn*Math.min(.105,Math.abs(v)*.008)+.17*controls[1])*lead.value/100;
  const error=target-m[i+3];
  lag+=(Math.atan2(Math.sin(error),Math.cos(error))*81-18*lag)*step;
  m[i+3]+=lag*step*.48;
 }
 const alpha=Math.max(0,Math.min(1,controls[0]/step));
 for(let j=0;j<4;j++){
  currentPose[j]=m[i+j];
  m[i+j]=previousPose[j]+alpha*(currentPose[j]-previousPose[j]);
 }
 try{return E.tick(w,h,k&~31,0)}
 finally{for(let j=0;j<4;j++)m[i+j]=currentPose[j]}
}
