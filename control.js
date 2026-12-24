const vehicle=new WebAssembly.Instance(new WebAssembly.Module(Uint8Array.from(atob("VEHICLE_BYTES"),x=>x.charCodeAt(0))),{env:Math}).exports;
let lag=0,turn=0,ready=false;
const controls=new Float64Array(2);
let cachedState;
const steerGain=1-Math.exp(-18/120);
const releaseGain=1-Math.exp(-24/120);
const yawGain=1-Math.exp(-23/120);
const previousPose=new Float64Array(4),currentPose=new Float64Array(4);
let padActive=false;
const padView=document.createElement('canvas');
padView.style.cssText='position:fixed;inset:0;width:100%;height:100%;pointer-events:none;z-index:10;display:none';
document.body.append(padView);
function drawPad(m,i){
 const w=innerWidth,h=innerHeight,g=padView.getContext('2d');
 if(padView.width!==w||padView.height!==h){padView.width=w;padView.height=h;}
 const x=m[i],z=m[i+1],scale=Math.min(w,h)/64;
 g.fillStyle='#192832';g.fillRect(0,0,w,h);
 g.save();g.translate(w/2,h*.54);g.scale(scale,-scale);g.translate(-x,-z);
 g.lineWidth=1/scale;
 const a=w/scale,b=h/scale;
 for(let axis=0;axis<2;axis++){
  const origin=axis?z:x,range=axis?b:a;
  for(let n=Math.floor((origin-range)/10)*10;n<=origin+range;n+=10){
   g.strokeStyle=n===0?'#ffbf57':n%50===0?'#84c9d8':'#354956';
   g.beginPath();
   if(axis){g.moveTo(x-a,n);g.lineTo(x+a,n);}
   else{g.moveTo(n,z-b);g.lineTo(n,z+b);}
   g.stroke();
  }
 }
 g.strokeStyle='#72dfae';
 for(const r of [10,20,30]){g.beginPath();g.arc(0,0,r,0,Math.PI*2);g.stroke();}
 g.translate(x,z);g.rotate(-m[i+2]);
 g.fillStyle='#ecf4ff';g.fillRect(-1,-2.36,2,4.72);
 g.fillStyle='#22688a';g.fillRect(-.85,.3,1.7,.9);
 g.fillStyle='#ff594f';g.fillRect(-1,-2.36,2,.34);
 g.restore();g.fillStyle='#deefff';g.font='12px monospace';
 for(let j=Math.floor((x-a/2)/50)*50;j<x+a/2;j+=50)
 for(let k=Math.floor((z-b)/50)*50;k<z+b;k+=50)
 g.fillText(j+','+k,w/2+(j-x)*scale+4,h*.54-(k-z)*scale-4);
 g.fillText('СЕВЕР ↑   10 м / клетка   '+Math.round(vehicle.velocity()*3.6)+' км/ч',12,h*.24);
}
function run(w,h,k,dt){
 if(cachedState?.buffer!==E.memory.buffer) cachedState=new Float64Array(E.memory.buffer);
 const m=cachedState,i=4022454;
 if(dt>.3){controls[0]=0;turn=lag=0;dt=0;}
 dt=Number.isFinite(dt)?Math.max(0,Math.min(dt,.1)):0;
 const pad=document.getElementById('testPad').checked;
 if(pad!==padActive){
  padActive=pad;ready=false;k|=32;
  padView.style.display=pad?'block':'none';
  document.querySelectorAll('header,footer').forEach(el=>{el.style.zIndex='20';if(getComputedStyle(el).position==='static')el.style.position='relative';});
 }
 if(!ready||k&32){vehicle.resetVehicle();ready=true;controls.fill(0);turn=lag=0;const frame=E.tick(w,h,k&32,0);if(pad){m.fill(0,i,i+4);drawPad(m,i);}for(let j=0;j<4;j++)previousPose[j]=m[i+j];aligned=Math.hypot(m[i]-spawnX,m[i+1]-spawnZ)<.1;return frame}
 const u=((k>>1)&1)-(k&1),step=1/120;
 controls[0]+=dt;
 while(controls[0]+1e-12>=step){
  controls[0]-=step;
  for(let j=0;j<4;j++)previousPose[j]=m[i+j];
  turn+=(u-turn)*(u?steerGain:releaseGain);
  vehicle.surface(m[i],m[i+1],m[i+2],(pad?8:0)|(assistABS.checked?1:0)|(assistTCS.checked?2:0)|(assistESP.checked?4:0));
  controls[1]=vehicle.integrate(turn*sens.value/100,k);
  const v=vehicle.velocity();
  const oldX=m[i],oldZ=m[i+1];
  m[i]+=v*step*Math.sin(m[i+2]);m[i+1]+=v*step*Math.cos(m[i+2]);
  const slip=vehicle.sideSpeed()*step;
  m[i]+=slip*Math.cos(m[i+2]);
  m[i+1]-=slip*Math.sin(m[i+2]);
  if(!pad)sweep(m,i,oldX,oldZ,controls[1]*step);
  for(let axis=0;!pad&&axis<2;axis++){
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
 try{if(pad)drawPad(m,i);const frame=E.tick(w,h,k&~31,0);m[4000175]=Math.abs(vehicle.velocity())*3.6;return frame}
 finally{for(let j=0;j<4;j++)m[i+j]=currentPose[j]}
}
