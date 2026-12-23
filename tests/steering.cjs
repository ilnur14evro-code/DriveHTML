const fs=require('node:fs');
const assert=require('node:assert/strict');
const vm=require('node:vm');
const source=fs.readFileSync('control.js','utf8');
const memory=new WebAssembly.Memory({initial:500});
const state=new Float64Array(memory.buffer);
function simulate(fps,key){
 state.fill(0,4022454,4022458);
 state[4000175]=60;
 const ctx={E:{memory,tick(){}},sens:{value:100},lead:{value:100}};
 vm.runInNewContext(source,ctx);
 ctx.run(1,1,32,0);
 for(let n=0;n<fps;n++) ctx.run(1,1,key,1/fps);
 const angle=state[4022456];
 ctx.run(1,1,32,0);
 ctx.run(1,1,0,1/30);
 assert.equal(state[4022456],angle);
 return angle;
}
const expected=simulate(120,2);
assert(expected>0);
for(const fps of [30,60,90,120,144]){
 assert(Math.abs(simulate(fps,2)-expected)<1e-10);
 assert(Math.abs(simulate(fps,1)+expected)<1e-10);
 assert.equal(simulate(fps,3),0);
}
