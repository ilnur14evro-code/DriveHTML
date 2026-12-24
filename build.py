import subprocess,base64,tempfile
with tempfile.TemporaryDirectory() as tmp:
 subprocess.run(['clang++','-std=c++20','-O2','engine/world.cpp','-o',tmp+'/world'],check=True)
 geometry=subprocess.check_output([tmp+'/world'],text=True)
 out=tmp+'/vehicle.wasm'
 subprocess.run(['clang++','--target=wasm32','-std=c++20','-O3','-nostdlib','-fno-builtin','-Wl,--no-entry,--allow-undefined,--export=contactImpulse,--export=impact,--export=surface,--export=integrate,--export=velocity,--export=transmission,--export=advance,--export=sideSpeed,--export=resetVehicle','engine/vehicle.cpp','-o',out],check=True)
 vehicle=base64.b64encode(open(out,'rb').read()).decode()
from pathlib import Path
s=Path('web/index.html').read_text().replace('</header>','<button id=pauseBtn>Ⅱ</button></header>').replace('<button data-k=8>', '<button data-k=16>РУЧН.</button><button data-k=8>').replace('</footer>', '</footer>'+Path('ui.html').read_text())
s=s.replace('onkeydown=e=>{','clearInput=()=>{keys={};last=0};onkeydown=e=>{if(prefs.open)return;').replace('function draw(t){let dt','function draw(t){if(prefs.open||(eco.checked&&last&&t-last<32)){requestAnimationFrame(draw);return}let dt').replace('*(.34+.22*b)','*(.34+.22*b)*sens.value/100').replace('target=yaw+turn*Math.min(.105,Math.abs(v)*.008)+.17*rot','target=yaw+(turn*Math.min(.105,Math.abs(v)*.008)+.17*rot)*lead.value/100')
s=s.replace("</footer>","</footer><script>"+Path("metrics.js").read_text()+"</script>")
s=s.replace("let dt=last?", "frameStats(t,typeof gl!==\"undefined\" \x26\x26 gl?\"WebGL\":\"Canvas\");let dt=last?")
start=s.index('let lag=')
marker='return E.tick(w,h,k,dt)}'
end=s.index(marker,s.index('let t=Math.min(dt',start))+len(marker)
s=s[:start]+(Path('engine/sweep.js').read_text().replace('WORLD_DATA',geometry)+Path('control.js').read_text().replace('VEHICLE_BYTES',vehicle))+s[end:]
Path('Racing.html').write_text(s)
