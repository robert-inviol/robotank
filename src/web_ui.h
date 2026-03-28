#pragma once

const char WEB_UI_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width,initial-scale=1,user-scalable=no">
<title>RoboTank</title>
<style>
*{margin:0;padding:0;box-sizing:border-box;-webkit-user-select:none;user-select:none}
body{background:#1a1a2e;color:#eee;font-family:system-ui;display:flex;flex-direction:column;
align-items:center;justify-content:center;height:100vh;overflow:hidden}
h1{font-size:1.4em;margin-bottom:8px;color:#0ff}
#status{font-size:0.8em;color:#888;margin-bottom:8px}
#pad{width:70vmin;height:70vmin;max-width:500px;max-height:500px;background:#16213e;
border-radius:50%;position:relative;touch-action:none;border:3px solid #0f3460}
#knob{width:20%;height:20%;background:radial-gradient(circle,#e94560,#c0392b);
border-radius:50%;position:absolute;pointer-events:none;
box-shadow:0 0 20px rgba(233,69,96,0.5)}
#info{margin-top:12px;font-size:0.9em;color:#aaa}
#speed-bar{width:70vmin;max-width:500px;height:8px;background:#16213e;border-radius:4px;margin-top:8px}
#speed-fill{height:100%;width:0%;background:#0ff;border-radius:4px;transition:width 0.1s}
</style>
</head>
<body>
<h1>RoboTank</h1>
<div id="status">connecting...</div>
<div id="pad"><div id="knob"></div></div>
<div id="speed-bar"><div id="speed-fill"></div></div>
<div id="info">drag to drive</div>
<script>
const pad=document.getElementById('pad'),knob=document.getElementById('knob'),
info=document.getElementById('info'),status=document.getElementById('status'),
speedFill=document.getElementById('speed-fill');
let R,KR,DEAD;
function measure(){R=pad.offsetWidth/2;KR=knob.offsetWidth/2;DEAD=R*0.1;}
measure();

let active=false,lastCmd='',stopSent=true;

function clamp(v,mn,mx){return Math.max(mn,Math.min(mx,v))}

function getPos(e){
  const r=pad.getBoundingClientRect(),t=e.touches?e.touches[0]:e;
  return{x:t.clientX-r.left-R, y:t.clientY-r.top-R};
}

function send(cmd,spd){
  const key=cmd+spd;
  if(key===lastCmd)return;
  lastCmd=key;
  stopSent=(cmd==='stop');
  fetch('/api/'+cmd+'?speed='+spd).catch(()=>{});
}

function doStop(){
  lastCmd='';
  if(!stopSent){
    stopSent=true;
    fetch('/api/stop').catch(()=>{});
    fetch('/api/stop').catch(()=>{});
  }
  knob.style.left=(R-KR)+'px';knob.style.top=(R-KR)+'px';
  info.textContent='stopped';speedFill.style.width='0%';
}

function update(x,y){
  const dist=Math.sqrt(x*x+y*y),angle=Math.atan2(-y,x);
  const clamped=Math.min(dist,R-KR);
  const nx=clamped*Math.cos(angle),ny=clamped*Math.sin(angle);
  knob.style.left=(R-KR+nx)+'px';
  knob.style.top=(R-KR-ny)+'px';

  if(dist<DEAD){send('stop',0);info.textContent='stopped';speedFill.style.width='0%';return;}

  const spd=clamp(Math.round((dist-DEAD)/(R-KR-DEAD)*100),0,100);
  speedFill.style.width=spd+'%';
  const deg=angle*180/Math.PI;

  let cmd;
  if(deg>=-45&&deg<45)cmd='right';
  else if(deg>=45&&deg<135)cmd='forward';
  else if(deg>=-135&&deg<-45)cmd='backward';
  else cmd='left';

  info.textContent=cmd+' '+spd+'%';
  send(cmd,spd);
}

pad.addEventListener('pointerdown',e=>{active=true;pad.setPointerCapture(e.pointerId);
  measure();const p=getPos(e);update(p.x,p.y);});
pad.addEventListener('pointermove',e=>{if(!active)return;const p=getPos(e);update(p.x,p.y);});
pad.addEventListener('pointerup',()=>{active=false;doStop();});
pad.addEventListener('pointercancel',()=>{active=false;doStop();});
window.addEventListener('blur',()=>{active=false;doStop();});
document.addEventListener('visibilitychange',()=>{if(document.hidden){active=false;doStop();}});

doStop();

setInterval(()=>{
  if(!active&&!stopSent)doStop();
  fetch('/api/status').then(r=>r.json()).then(d=>{
    status.textContent='uptime '+d.uptime+'s | rssi '+d.clients+'dBm';
  }).catch(()=>{status.textContent='disconnected';});
},3000);
</script>
</body>
</html>
)rawliteral";
