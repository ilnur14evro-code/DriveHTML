const statsPanel=document.createElement('output');
statsPanel.style.cssText='position:fixed;left:1%;top:12%;color:white;background:#000a;font:12px monospace;pointer-events:none;z-index:30';
document.body.append(statsPanel);
const frameStats=(()=>{
 const times=new Float64Array(300),sorted=new Float64Array(300);
 let count=0,index=0,previous=0,refresh=0;
 return (time,backend)=>{
  const elapsed=time-previous;
  previous=time;
  if(elapsed<=0||elapsed>1000)return;
  times[index]=elapsed;
  index=(index+1)%times.length;
  count=Math.min(count+1,times.length);
  if(time-refresh<1000)return;
  refresh=time;
  sorted.set(times);
  const samples=sorted.subarray(0,count).sort();
  const ms=q=>samples[Math.ceil(count*q)-1].toFixed(1);
  const fps=Math.round(1000*count/samples.reduce((a,b)=>a+b,0));
  statsPanel.textContent=`${backend} · ${fps} FPS · p50/95/99: ${ms(.5)}/${ms(.95)}/${ms(.99)} мс`;
 };
})();
addEventListener('keydown',event=>{if(event.code==='F3'){event.preventDefault();statsPanel.hidden=!statsPanel.hidden}});
