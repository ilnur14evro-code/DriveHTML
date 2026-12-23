let lag=0,turn=0,ready=false;
const controls=new Float64Array(5);
function run(w,h,k,dt){
 const m=new Float64Array(E.memory.buffer),i=4022454;
 if(!ready||k&32){ready=true;controls.fill(0);turn=lag=0;return E.tick(w,h,k,dt)}
 const v=m[4000175]/3.6,u=((k>>1)&1)-(k&1),step=1/120;
 controls[0]+=dt;
 while(controls[0]>=step){
  controls[0]-=step;
  turn+=(u-turn)*(1-Math.exp(-step*(u?18:24)));
  const desired=turn*v/(4.8+.035*v*v)*(.34+((k&16)?.22:0))*sens.value/100;
  controls[1]+=(desired-controls[1])*(1-Math.exp(-step*23));
  m[i+2]+=controls[1]*step;
  const target=m[i+2]+(turn*Math.min(.105,Math.abs(v)*.008)+.17*controls[1])*lead.value/100;
  const error=target-m[i+3];
  lag+=(Math.atan2(Math.sin(error),Math.cos(error))*81-18*lag)*step;
  m[i+3]+=lag*step*.48;
 }
 return E.tick(w,h,k,dt)
}
