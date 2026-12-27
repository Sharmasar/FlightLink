#pragma once
#include <Arduino.h>
// Offline, served from the ESP32. The copy in Preview.html uses simulated inputs on file://.
static const char STATION[] PROGMEM = R"FLHTML(<!DOCTYPE html>
<html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>FlightLink | Attitude station</title>
<style>
*{box-sizing:border-box}body{color:#edf5fd;background:#081320;margin:0;font:16px system-ui,sans-serif;color-scheme:dark}
main{max-width:1150px;margin:auto;padding:clamp(12px,3vw,40px)}
header,.row,footer{display:flex;align-items:center;justify-content:space-between;gap:14px;flex-wrap:wrap}
header{padding-bottom:18px}h1{font:italic 800 24px system-ui;letter-spacing:3px;margin:0}h1 span{color:#75dcff}
small,.tag,label,output{font:14px ui-monospace,Consolas,monospace;color:#abd0e2}
.tag{font-weight:bold;color:#68dfbd;padding:8px 12px;background:#10332e;border-radius:6px}
.warn{background:#492a21;color:#ffbe8f}
#stage{position:relative;min-width:0;background:radial-gradient(ellipse at center,#244961,#0e2133 75%);overflow:hidden;border-radius:14px}
#stage small{position:absolute;left:18px;top:16px}canvas{display:block;width:100%}
#model{height:clamp(280px,43vw,470px)}
#hud{max-width:242px;margin:0 auto}article{display:grid;grid-template-columns:1.75fr 1fr;gap:18px}
aside{background:#112538;border:1px solid #294258;border-radius:14px;padding:20px;display:flex;flex-direction:column;justify-content:center;gap:18px}
b{display:block;font:500 clamp(21px,3vw,36px) ui-monospace,Consolas,monospace;letter-spacing:-1px;margin-top:4px}
#flag{position:absolute;bottom:18px;left:50%;transform:translateX(-50%);white-space:nowrap;font-size:14px}
footer{border-top:1px solid #334c5e;margin-top:20px;padding:18px 0}
button{font:600 15px system-ui;color:#ecf9ff;background:#224660;border:1px solid #5681a0;border-radius:7px;padding:10px 15px;cursor:pointer}
button:hover{background:#135678}button:disabled{opacity:.5;cursor:default}input{display:block;accent-color:#6ce0ff;margin:10px 0;width:100%}
label{flex:1;min-width:110px}p{font-size:14px;line-height:1.55;color:#bcd1df}
#detail{margin-top:16px}#detail output{color:#80d5ed}
[hidden]{display:none!important}
@media(max-width:700px){article{grid-template-columns:1fr}aside{display:grid;grid-template-columns:1fr 1.5fr;gap:10px;padding:12px}#hud{width:100%}aside .row{justify-content:space-evenly}#stage small{font-size:12px}}
</style></head>
<body><main>
<header><h1>FLIGHT<span>LINK</span></h1><small id="mode">ATTITUDE STATION</small><div id="status" role="status" class="tag warn">WAITING</div></header>
<article>
<div id="stage"><small id="view">REAR VIEW / FIXED CAMERA</small><canvas id="model" aria-label="Three-dimensional aircraft showing roll and pitch"></canvas><span class="tag warn" id="flag">NO DATA</span></div>
<aside><canvas id="hud" width="500" height="500" aria-label="Artificial horizon"></canvas><div class="row">
<div><small>ROLL</small><b id="rv">--</b></div><div><small>PITCH</small><b id="pv">--</b></div></div></aside>
</article>
<div id="detail" class="row"><small>Gravity only &nbsp;<output id="raw">--</output></small><small>Display updates &nbsp;<output id="hz">--</output></small><small>Sample &nbsp;<output id="num">--</output></small></div>
<footer id="sim" hidden><label>Roll input<input type="range" min="-45" max="45" value="23" id="roll"></label><label>Pitch input<input type="range" min="-35" max="35" value="8" id="pitch"></label><button id="level">Level</button><button id="cut">Pause feed</button></footer>
<footer id="live" hidden><button id="start">Record CSV</button><span id="count">0 samples</span><button id="save" disabled>Save CSV</button></footer>
<p id="note"></p><p>Sensor +X toward the nose, +Y to the left, +Z up. Positive roll means right wing down. Positive pitch means nose up. Handheld tilt only. No heading or position estimate.</p>
</main>
<script>
'use strict';
const $=id=>document.getElementById(id),sim=location.protocol==='file:',k=Math.PI/180;
let bank=0,pitch=0,last=-Infinity,lastID='',rows=[],recording=false,paused=false,arrivals=[],simN=0,had=false,reason='WAITING';
function drawPlane(){
 const cv=$('model'),w=cv.clientWidth,h=cv.clientHeight;
 if(!w||!h)return;
 const d=Math.min(2,window.devicePixelRatio||1);
 if(cv.width!==Math.round(w*d)||cv.height!==Math.round(h*d)){cv.width=Math.round(w*d);cv.height=Math.round(h*d)}
 const c=cv.getContext('2d');c.setTransform(d,0,0,d,0,0);c.clearRect(0,0,w,h);
 const S=Math.min(w/7.1,h/6.8),R=k*bank,P=k*pitch,A=k*27,B=k*18;
 const sin=Math.sin,cos=Math.cos;
 // x right, y up, z forward. Roll around the body, pitch, then fixed view.
 function point([x,y,z],fixed){
  const a=fixed?x:x*cos(R)+y*sin(R),b=fixed?y:y*cos(R)-x*sin(R);
  const u=fixed?b:b*cos(P)+z*sin(P),v=fixed?z:z*cos(P)-b*sin(P);
  const X=a*cos(B)-v*sin(B),Z=v*cos(B)+a*sin(B);
  const Y=u*cos(A)+Z*sin(A),depth=Z*cos(A)-u*sin(A);
  const s=S*13/(13+depth);
  return [w/2+X*s,h*.49-Y*s,depth];
 }
 function line(a,b,color,thick){
  c.beginPath();c.moveTo(a[0],a[1]);c.lineTo(b[0],b[1]);c.strokeStyle=color;c.lineWidth=thick;c.stroke();
 }
 for(let i=-9;i<=10;i++){
  line(point([i,-2.6,-5],1),point([i,-2.6,12],1),'#5ca1b933',1);
  line(point([-8,-2.6,i],1),point([8,-2.6,i],1),'#5ca1b933',1);
 }
 const faces=[];
 function face(pts,fill){
  const p=pts.map(t=>point(t,false));faces.push([p.reduce((z,t)=>z+t[2],0)/p.length,p,fill])
 }
 const ivory='#eaf3f9',orange='#ff873f',ink='#234662';
 function foil(l,r,front,back,top,paint){
  const q=(x,y)=>[[x,top+y,front(x)],[x,top+y,back(x)]];
  const [a,b]=q(l,0),[e,f]=q(r,0),[aa,bb]=q(l,-.065),[ee,ff]=q(r,-.065);
  face([a,e,f,b],paint);face([aa,ee,ff,bb],'#8baabe');
  face([b,f,ff,bb],paint===ivory?'#9bbacc':paint);face([a,b,bb,aa],paint);face([e,f,ff,ee],paint);
 }
 for(const side of [-1,1]){
  const ends=[.12,.45,.9,1.35,1.8,2.30,2.43,2.55,2.96];
  for(let i=1;i<ends.length;i++)foil(side*ends[i-1],side*ends[i],x=>.91-.24*Math.abs(x),x=>-.36-.014*Math.abs(x),.04,i===8?orange:i===6?ink:ivory);
  foil(side*.06,side*.92,x=>-1.21-.36*Math.abs(x),x=>-1.83,.16,ivory);
  foil(side*.92,side*1.05,x=>-1.21-.36*Math.abs(x),x=>-1.83,.16,orange);
 }
 function body(rings,palette){
  function vertex([z,rx,ry,y],i){return [rx*cos(i*Math.PI/6),y+ry*sin(i*Math.PI/6),z]}
  for(let j=1;j<rings.length;j++)for(let i=0;i<12;i++){
   const u=rings[j-1],v=rings[j];
   face([vertex(u,i),vertex(v,i),vertex(v,i+1),vertex(u,i+1)],palette[i%12]);
  }
 }
 body([[-1.94,.02,.02,.10],[-1.66,.09,.11,.10],[-1,.14,.16,.05],[0,.24,.24,.02],[.68,.245,.245,0],[1.28,.2,.21,0],[1.75,.13,.13,0],[2.04,.005,.005,0]],
 ['#d6e4ec','#edf5ff','#fff','#fffcf8','#d6e8f5','#aac3d8','#7898b0','#7390a9','#7291a9','#789ab0','#9db6cf','#b7cddd']);
 body([[.05,.03,.03,.237],[.44,.168,.143,.203],[.85,.173,.175,.18],[1.21,.128,.115,.163],[1.46,.01,.02,.15]],
 ['#16344d','#2e647e','#4797b4','#75bdd2','#345f7b','#203f5b',ink,ink,ink,ink,ink,ink]);
 for(const x of [-.035,.035]){
  face([[x,.14,-.91],[x,.8,-1.55],[x,.8,-1.81],[x,.14,-1.85]],'#bacfdf');
  face([[x,.8,-1.55],[x,.96,-1.68],[x,.96,-1.81],[x,.8,-1.81]],orange);
 }
 faces.sort((a,b)=>b[0]-a[0]);
 c.lineWidth=.75;c.lineJoin='round';
 for(const [,pts,color] of faces){c.beginPath();for(const [x,y] of pts)c.lineTo(x,y);c.closePath();c.fillStyle=color;c.strokeStyle=color;c.fill();c.stroke()}
}
function horizon(){
 const c=$('hud').getContext('2d');c.save();c.clearRect(0,0,500,500);c.translate(250,250);c.beginPath();c.arc(0,0,238,0,2*Math.PI);c.clip();
 c.save();c.rotate(-bank*k);c.translate(0,4*pitch);
 c.fillStyle='#227ab6';c.fillRect(-600,-600,1200,600);c.fillStyle='#a66337';c.fillRect(-600,0,1200,600);
 c.fillStyle='#fff';c.fillRect(-500,-2,1000,4);c.font='23px monospace';c.textAlign='center';
 for(let i=-35;i<=35;i+=5){if(!i)continue;let L=i%10?22:52;c.fillRect(-L,-4*i-1,L*2,2);if(L===52)c.fillText(Math.abs(i),-78,-4*i+8)}
 c.restore();c.fillStyle='#ffdc69';c.fillRect(-160,-5,110,10);c.fillRect(50,-5,110,10);c.fillRect(-7,-7,14,14);
 c.strokeStyle='#081520';c.lineWidth=20;c.stroke();c.restore();
}
function draw(){
 drawPlane();horizon();
 if(had){$('rv').textContent=bank.toFixed(1)+'°';$('pv').textContent=pitch.toFixed(1)+'°'}
}
function statusNow(){
 const now=performance.now(),ok=now-last<=500;
 arrivals=arrivals.filter(t=>now-t<1000);
 $('status').textContent=ok?(sim?'SIMULATED':'LIVE'):(had?'STALE':reason);
 $('status').className=ok?'tag':'tag warn';
 $('flag').hidden=ok;$('flag').textContent=(had?'FROZEN / ':'')+reason;
 $('hz').textContent=sim?'Preview':arrivals.length+' / s';
}
function accept(q){
 if(![q.n,q.ms,q.r,q.p,q.ar,q.ap,q.g].every(Number.isFinite))return;
 const id=q.n+'-'+q.ms;
 if(id===lastID)return;lastID=id;
 last=performance.now();had=true;arrivals.push(last);bank=q.r;pitch=q.p;reason='NO FRESH DATA';
 $('raw').textContent=q.ar.toFixed(1)+'° / '+q.ap.toFixed(1)+'°';$('num').textContent=String(q.n);
 if(recording){
  rows.push([Math.round(last),q.ms,q.n,q.r,q.p,q.ar,q.ap,q.g].join(','));
  if(rows.length>=20000)record(false);
  $('count').textContent=rows.length+' samples';$('save').disabled=false;
 }
 draw();statusNow();
}
function record(yes){recording=yes;$('start').textContent=yes?'Stop':'Resume'}
$('start').onclick=()=>record(!recording);
$('save').onclick=()=>{
 record(false);
 const header='browser_ms,board_ms,sample,roll_deg,pitch_deg,gravity_roll_deg,gravity_pitch_deg,norm_g';
 const url=URL.createObjectURL(new Blob([[header,...rows].join('\n')],{type:'text/csv'}));
 const a=document.createElement('a');a.href=url;a.download='flightlink-'+Date.now()+'.csv';a.click();setTimeout(()=>URL.revokeObjectURL(url),2000);
 rows=[];$('save').disabled=true;$('start').textContent='Record CSV';$('count').textContent='0 samples';
};
async function poll(){
 const control=new AbortController(),begin=performance.now(),timer=setTimeout(()=>control.abort(),450);
 try{
  const r=await fetch('/pose',{cache:'no-store',signal:control.signal});
  if(r.ok){const q=await r.json();if(performance.now()-begin<450)accept(q)}
  else reason=r.status===503?'CHECK IMU / TILT':'SERVER ERROR';
 }catch(e){reason='NO RESPONSE'}
 finally{clearTimeout(timer);setTimeout(poll,Math.max(5,50-(performance.now()-begin)))}
}
$('mode').textContent=sim?'OFFLINE PREVIEW / NO SENSOR':'ESP32-S3 / WI-FI';
$('sim').hidden=!sim;$('live').hidden=sim;
$('note').textContent=sim?'These sliders supply synthetic angles. Pause, change the input and resume. To see hardware data, open the board address printed over USB.':'Keep this tab visible. CSV logs the readings received here. Save before reloading. Gaps in sample numbers are expected because the browser polls slower than the sensor.';
window.addEventListener('resize',draw);draw();setInterval(statusNow,100);
if(sim){
 function step(){if(paused)return;const r=+$('roll').value,p=+$('pitch').value;accept({n:++simN,ms:performance.now(),r,p,ar:r,ap:p,g:1})}
 $('level').onclick=()=>{$('roll').value=0;$('pitch').value=0;step()};
 $('cut').onclick=()=>{paused=!paused;$('cut').textContent=paused?'Resume feed':'Pause feed';step()};
 $('roll').oninput=$('pitch').oninput=step;step();setInterval(step,100);
}else poll();
</script>
</body></html>)FLHTML";
