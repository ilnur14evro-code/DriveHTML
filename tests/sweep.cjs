const assert=require('node:assert/strict'),fs=require('fs');
const src=fs.readFileSync('engine/sweep.js','utf8');
function test(obj,x,z,end,rot){
 const f=new Function('WORLD_DATA','vehicle',src+';aligned=true;return sweep;');
 let hits=0;
 f([0,0,[obj]],{contactImpulse(){hits++}})(end,0,x,z,rot);
 return hits;
}
let car=[10,0,0];
assert.equal(test([0,0,.3,.3,0],-10,0,car,0),1);
assert(Math.abs(car[0]+1.3001)<1e-6);
car=[0,0,0];
assert.equal(test([0,0,2,4,2],0,0,car,0),1);
assert(car[0]>3);
car=[0,0,0];
assert.equal(test([2,0,.17,.17,1],0,0,car,Math.PI/2),1);
assert(car[2]>0&&car[2]<Math.PI/2);
assert.equal(test([8,8,1,1,2],0,0,[1,0,0],.1),0);
