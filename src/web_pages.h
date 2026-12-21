#pragma once
#include <Arduino.h>

// Layout editor served at http://bedside.local/  (GUESS: not browser-tested on a device yet)
static const char EDITOR_HTML[] PROGMEM = R"HTML(<!doctype html>
<html><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>Bedside layout</title>
<style>
body{font:14px system-ui,sans-serif;background:#16181b;color:#e6e8ea;margin:0;padding:12px}
a{color:#7ab}
#wrap{display:flex;flex-wrap:wrap;gap:16px}
#canvas{position:relative;flex:none;overflow:hidden;background-color:#101214;border:1px solid #444;touch-action:none;
 background-image:linear-gradient(#2a2e33 1px,transparent 1px),linear-gradient(90deg,#2a2e33 1px,transparent 1px);background-size:30px 30px}
#cwrap{display:grid;grid-template-columns:22px auto;grid-template-rows:18px auto}
#collab,#rowlab{position:relative;color:#9aa;font-size:11px;user-select:none}
#collab span,#rowlab span{position:absolute;text-align:center;box-sizing:border-box}
#collab span{top:2px}
#rowlab span{right:4px}
.b span{max-width:100%;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.b.sl span.ent{color:#9aa}
.b{position:absolute;box-sizing:border-box;display:flex;flex-direction:column;align-items:center;justify-content:center;
 text-align:center;color:#fff;cursor:move;user-select:none;overflow:hidden;font-family:Montserrat,"Segoe UI",system-ui,sans-serif;font-weight:500}
.b svg{flex:none;fill:currentColor}
.b.sl{background:#23272b!important;align-items:flex-start;justify-content:flex-start}
.b i{position:absolute;display:block}
.b.sel{outline:2px solid #fff}
.h{position:absolute;right:0;bottom:0;width:18px;height:18px;background:#fff8;cursor:nwse-resize}
#form{width:280px}
label{display:block;margin:6px 0 2px;color:#9aa}
input,select,button{width:100%;box-sizing:border-box;padding:6px;background:#23262a;color:#eee;border:1px solid #444;border-radius:6px}
button{cursor:pointer;margin-top:6px}
.tab{display:inline-block;width:auto;padding:6px 10px;margin-right:4px}
.tab.on{background:#3d7bd9}
small{color:#9aa}
</style></head><body>
<h3>Bedside layout editor &nbsp; <small><a href="/settings">Settings</a> &middot; <a href="/update">Update</a> &middot; <span id="ver"></span></small></h3>
<div style="margin:6px 0">Editing the <select id="orient" style="width:auto"><option value="landscape">Landscape layout (480 x 280)</option><option value="portrait">Portrait layout (320 x 440)</option></select> <small id="orientnote"></small>
 <div style="margin-top:6px">Screen rotation: <select id="rot" style="width:auto"><option value="0">0 (landscape)</option><option value="1">90 clockwise (portrait)</option><option value="2">180 (landscape upside down)</option><option value="3">90 counter-clockwise (portrait)</option></select> <button id="rotgo" style="width:auto;display:inline-block;margin:0 0 0 6px">Rotate screen &amp; restart</button> <small>The layout selector above only chooses which layout you are editing, it does not turn the screen.</small></div></div>
<div id="tabs"></div>
<div id="wrap">
<div><div id="cwrap"><div></div><div id="collab"></div><div id="rowlab"></div><div id="canvas"></div></div><small id="areanote"></small></div>
<div id="form">
 <button id="add">+ Add button</button><button id="addsl">+ Add slider</button><button id="addcam">+ Add camera button</button><button id="addth">+ Add thermostat</button><button id="addval">+ Add value tile</button>
 <div id="props" style="display:none">
  <label>Label</label><input id="label">
  <label>Entity <small id="entnote"></small></label><input id="entity_id" list="ents" placeholder="light.bedside" autocomplete="off">
  <datalist id="ents"></datalist>
  <button id="reload">Reload entity list from Home Assistant</button>
  <label>Size and position, in grid cells (1 cell = 20 px; steps of a quarter cell)</label>
  <div id="cells" style="display:grid;grid-template-columns:1fr 1fr;gap:6px">
   <span><small>Width</small><input id="cw" type="number" min="2" step="0.25"></span>
   <span><small>Height</small><input id="ch" type="number" min="2" step="0.25"></span>
   <span><small>Column</small><input id="cx" type="number" min="0" step="0.25"></span>
   <span><small>Row</small><input id="cy" type="number" min="0" step="0.25"></span>
  </div>
  <div id="sizeinfo"><small></small></div>
  <div id="btnprops">
   <div id="actwrap"><label>Action</label><select id="action"></select></div>
   <label>Icon</label><select id="icon"></select>
   <div id="slwrap"><label style="margin-top:10px"><input id="withslider" type="checkbox" style="width:auto"> Also show a slider for this entity</label>
   <small id="slnote"></small></div>
  </div>
  <div id="camprops" style="display:none">
   <label>IP camera URL <small>(leave empty if you pick a Home Assistant camera in the Entity box above)</small></label>
   <input id="url" placeholder="http://user:pass@192.168.1.50/mjpeg" autocomplete="off">
   <label><input id="fullbright" type="checkbox" style="width:auto"> Force full screen brightness while the camera is open</label>
   <small>Tapping the button opens the camera full screen; tap or swipe to close. Needs an MJPEG or JPEG snapshot URL. RTSP is not supported.</small>
  </div>
  <div id="thprops" style="display:none">
   <label>Typical settings <small>(fills in unit, limits and step; you can still change them)</small></label>
   <select id="tpreset"><option value="">Choose...</option>
    <option value="F1">Fahrenheit, home: 60 to 85, whole degrees</option>
    <option value="F2">Fahrenheit, wide: 50 to 90, whole degrees</option>
    <option value="F3">Fahrenheit, home: 60 to 85, half degrees</option>
    <option value="C1">Celsius, home: 16 to 28, half degrees</option>
    <option value="C2">Celsius, wide: 10 to 30, half degrees</option>
    <option value="D">Clear (use the thermostat's own limits)</option></select>
   <label><input id="thalf" type="checkbox" style="width:auto"> Half-degree steps <small>(unticked: each tap changes the set point by 1 degree)</small></label>
   <label>Unit <small>(blank = degree sign; write &deg;F for Fahrenheit)</small></label><input id="tunit" placeholder="&deg;F or &deg;C" autocomplete="off">
   <label>Lowest / highest set point <small id="limnote">(blank = from the thermostat)</small></label>
   <div style="display:grid;grid-template-columns:1fr 1fr;gap:6px"><input id="tmin" type="number" placeholder="min"><input id="tmax" type="number" placeholder="max"></div>
   <small>Shows the current temperature and the set point of a climate entity. Tap - and + to change the set point; it is sent when you stop tapping. Tile text and buttons scale to the tile size.</small>
  </div>
  <div id="valprops" style="display:none">
   <label>Attribute to show <small>(blank = the entity's state)</small></label><input id="vattr" placeholder="battery_level" autocomplete="off">
   <label>Subtitle <small>(text; optional)</small></label><input id="subtitle" placeholder="Charging: {}" autocomplete="off">
   <label>Subtitle from another entity <small>(optional: its state replaces {} in the subtitle, or follows it)</small></label>
   <input id="sub_entity" list="ents" placeholder="binary_sensor.tesla_charging" autocomplete="off">
   <label>Attribute of that entity <small>(blank = its state)</small></label><input id="sub_attr" autocomplete="off">
   <label>Unit <small>(blank = the unit Home Assistant reports)</small></label><input id="vunit" placeholder="%" autocomplete="off">
   <label>Decimals <small>(blank = automatic)</small></label><input id="decimals" type="number" min="0" max="3">
   <label>When tapped</label><select id="vaction"></select>
   <label>Send the action to <small>(blank = this tile's entity)</small></label><input id="action_entity" list="ents" placeholder="light.bedside" autocomplete="off">
   <label><input id="bar" type="checkbox" style="width:auto"> Show a level bar</label>
   <label>Bar empty / full at <small>(blank = 0 / 100)</small></label>
   <div style="display:grid;grid-template-columns:1fr 1fr;gap:6px"><input id="vmin" type="number" placeholder="0"><input id="vmax" type="number" placeholder="100"></div>
   <small>Shows the entity's value big, with the label as title and the subtitle below. Text and bar scale to the tile size.</small>
  </div>
  <div id="slprops">
   <label>Slider controls</label><select id="attr"><option value="">Default for this device</option><option value="brightness">Light brightness</option><option value="color_temp">Light color temperature</option></select>
   <label>Min (blank = default)</label><input id="min" type="number">
   <label>Max (blank = default)</label><input id="max" type="number">
  </div>
  <label>Color</label><input id="color" type="color">
  <button id="del">Delete</button>
 </div>
 <hr><button id="addpage">+ Add page</button><button id="renpage">Rename page</button><button id="delpage">Delete page</button>
 <button id="save" style="background:#2d7a3e">Save &amp; apply</button>
 <div id="msg"></div>
</div></div>
<script>
const $=id=>document.getElementById(id);
fetch('/api/version').then(r=>r.text()).then(v=>$('ver').textContent='v'+v);
let S=1.5,W=480,H=280;const G=20,SMAX=1.5;  // G = grid cell in screen pixels
let orient='landscape';
const Q=G/4;  // moving and resizing snap to a quarter of a grid cell (5 px)
const cells=v=>Math.round(v/G*100)/100;
const ICONS=['','power','eye','home','play','pause','bell','settings','ok','wifi','audio','charge','image','video','fan'];
const ACTIONS=[['toggle','Toggle'],['on','Turn on'],['off','Turn off'],['scene','Activate scene'],['script','Run script'],['press','Press button'],['open','Cover: open'],['close','Cover: close'],['stop','Cover: stop'],['lock','Lock'],['unlock','Unlock'],['play_pause','Media: play/pause']];
let L={pages:[]},pi=0,sel=null;
ICONS.forEach(i=>$('icon').add(new Option(i||'(none)',i)));
ACTIONS.forEach(a=>$('action').add(new Option(a[1],a[0])));
[['','Nothing'],...ACTIONS,['camera','Open camera view (entity must be a camera)']].forEach(a=>$('vaction').add(new Option(a[1],a[0])));
// The preview is the device screen area (W x H px) scaled by S, so one grid cell is always G*S px and every element
// uses the same scale. S shrinks on narrow browsers so the whole area fits without scrolling.
function fit(){
 S=Math.max(0.4,Math.min(SMAX,(document.documentElement.clientWidth-26)/W));
 const c=$('canvas');c.style.width=W*S+'px';c.style.height=H*S+'px';c.style.backgroundSize=G*S+'px '+G*S+'px';
 // Number the grid: columns across the top, rows down the left (each label sits in the middle of its cell).
 const cl=$('collab'),rl=$('rowlab');cl.style.height='18px';cl.style.width=W*S+'px';rl.style.width='22px';rl.style.height=H*S+'px';
 cl.innerHTML='';rl.innerHTML='';
 for(let i=0;i<W/G;i++){const e=document.createElement('span');e.textContent=i+1;e.style.left=i*G*S+'px';e.style.width=G*S+'px';cl.appendChild(e)}
 for(let i=0;i<H/G;i++){const e=document.createElement('span');e.textContent=i+1;e.style.top=(i*G*S+G*S/2-7)+'px';rl.appendChild(e)}
 $('areanote').textContent='Preview of the device screen area: '+W+' x '+H+' px = '+W/G+' x '+H/G+' cells';
}
let rzT;addEventListener('resize',()=>{clearTimeout(rzT);rzT=setTimeout(()=>{fit();if(L.pages.length)draw()},120)});
function loadLayout(){
 W=orient=='portrait'?320:480;H=orient=='portrait'?440:280;
 fit();
 fetch('/api/layout?o='+orient).then(r=>r.json()).then(j=>{L=j;mergeLinked(L);pi=0;sel=null;if(!L.pages.length)L.pages=[{name:'Page 1',buttons:[]}];draw()});
}
$('rotgo').onclick=async()=>{if(!confirm('Rotate the screen and restart the device?'))return;await fetch('/api/config',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({rotation:+$('rot').value})});$('msg').textContent='Restarting with the new rotation...'};
fetch('/api/config').then(r=>r.json()).then(j=>{orient=(j.rotation&1)?'portrait':'landscape';$('orient').value=orient;$('rot').value=j.rotation;
 $('orientnote').textContent='Screen is currently '+(orient=='portrait'?'portrait':'landscape')+'. Each orientation has its own layout.';loadLayout()}).catch(loadLayout);
$('orient').onchange=()=>{if(confirm('Switch layout? Unsaved changes to this one are lost.')){orient=$('orient').value;loadLayout()}else $('orient').value=orient};
function loadEnts(refresh){
 fetch('/api/entities'+(refresh?'?refresh=1':'')).then(r=>r.json()).then(j=>{
  $('ents').innerHTML='';j.entities.forEach(e=>{const o=document.createElement('option');o.value=e[0];o.label=e[1];$('ents').appendChild(o)});
  $('entnote').textContent=j.connected?(j.entities.length+' devices'+(j.loading?' (loading...)':'')+' via '+j.endpoint):'(Home Assistant not connected; type the id)';
  if(j.loading)setTimeout(()=>loadEnts(false),1500)});
}
loadEnts(false);
$('reload').onclick=()=>loadEnts(true);
// Simple stand-ins for the LVGL symbol font used on the device (same names as the Icon list).
const ICON_SVG={
 power:'<svg viewBox="0 0 24 24"><path d="M11 2h2v10h-2z"/><path d="M6.3 5.6l1.4 1.4a7 7 0 1 0 8.6 0l1.4-1.4a9 9 0 1 1-11.4 0z"/></svg>',
 eye:'<svg viewBox="0 0 24 24"><path d="M12 5C6.5 5 2.7 9 1 12c1.7 3 5.5 7 11 7s9.3-4 11-7c-1.7-3-5.500-7-11-7zm0 11a4 4 0 1 1 0-8 4 4 0 0 1 0 8z"/><circle cx="12" cy="12" r="2"/></svg>',
 home:'<svg viewBox="0 0 24 24"><path d="M12 3L1 12h3v9h6v-6h4v6h6v-9h3z"/></svg>',
 play:'<svg viewBox="0 0 24 24"><path d="M6 3l15 9-15 9z"/></svg>',
 pause:'<svg viewBox="0 0 24 24"><path d="M5 3h5v18H5zM14 3h5v18h-5z"/></svg>',
 bell:'<svg viewBox="0 0 24 24"><path d="M12 2a1.500 1.500 0 0 1 1.500 1.500V4.500A6.500 6.500 0 0 1 18.500 11v5l2.500 3H3l2.500-3v-5A6.500 6.500 0 0 1 10.500 4.500V3.500A1.500 1.500 0 0 1 12 2zM9.500 20h5a2.500 2.500 0 0 1-5 0z"/></svg>',
 settings:'<svg viewBox="0 0 24 24"><path d="M10 2h4l.6 3 1.800.8 2.600-1.700 2.800 2.800-1.700 2.600.8 1.800 3 .6v4l-3 .6-.8 1.800 1.700 2.600-2.800 2.800-2.600-1.700-1.800.8-.6 3h-4l-.6-3-1.800-.8-2.600 1.700-2.800-2.800 1.700-2.600-.8-1.800-3-.6v-4l3-.6.8-1.800L4.200 7.900 7 5.100l2.600 1.700L11.400 6zM12 9a3 3 0 1 0 0 6 3 3 0 0 0 0-6z" fill-rule="evenodd"/></svg>',
 ok:'<svg viewBox="0 0 24 24"><path d="M9 16.200L4.800 12 3.400 13.400 9 19 21 7l-1.400-1.400z" stroke="currentColor" stroke-width="1.500"/></svg>',
 wifi:'<svg viewBox="0 0 24 24"><path d="M12 19.500l-3-3a4.200 4.200 0 0 1 6 0zM4.700 11.600l1.800 1.800a8.500 8.500 0 0 1 11 0l1.800-1.800a11 11 0 0 0-14.600 0zM1.100 8l1.800 1.800a13.500 13.500 0 0 1 18.200 0L22.900 8a16 16 0 0 0-21.800 0z"/></svg>',
 audio:'<svg viewBox="0 0 24 24"><path d="M3 9h4l5-5v16l-5-5H3zM15 8.500a5 5 0 0 1 0 7l-1.200-1.200a3.300 3.300 0 0 0 0-4.600zM17.500 6a8.500 8.500 0 0 1 0 12l-1.200-1.200a6.800 6.800 0 0 0 0-9.600z"/></svg>',
 charge:'<svg viewBox="0 0 24 24"><path d="M13 2L4 14h6l-2 8 10-13h-6z"/></svg>',
 image:'<svg viewBox="0 0 24 24"><path d="M2 4h20v16H2zm2 2v9l4-4 4 4 3-3 5 5V6zm12 3a2 2 0 1 0 0-.1z" fill-rule="evenodd"/></svg>',
 video:'<svg viewBox="0 0 24 24"><path d="M2 5h14v14H2zM18 9.500L22 7v10l-4-2.500z"/></svg>',
 fan:'<svg viewBox="0 0 24 24"><g id="fb"><rect x="10" y="2" width="5" height="7" rx="2.500"/></g><use href="#fb" transform="rotate(90 12 12)"/><use href="#fb" transform="rotate(180 12 12)"/><use href="#fb" transform="rotate(270 12 12)"/><path d="M12 9a3 3 0 1 0 0 6 3 3 0 0 0 0-6zm0 2a1 1 0 1 1 0 2 1 1 0 0 1 0-2z" fill-rule="evenodd"/></svg>'};
// Same rules as the device (btnFit in ui.cpp): the label takes the largest of 18/16/14/12 px that fits the width (wrapping to 2 lines,
// cut with "...", at 12 px); if label + icon are too tall the icon shrinks first (24/18/14/12), then the label font, and only as a
// last resort the icon is left out. A slider built into the button takes its bottom third (18..34 px) and its track shrinks with it.
// Measured with the browser's font, so it can differ by a few pixels from the device.
const mctx=document.createElement('canvas').getContext('2d');
const LPX=[18,16,14,12],LH=[21,18,16,15],IPX=[24,18,14,12],IH=[27,21,16,15];
const tw=(t,px)=>{mctx.font='500 '+px+'px Montserrat,"Segoe UI",system-ui,sans-serif';return mctx.measureText(t).width};
const slArea=h=>Math.max(18,Math.min(34,Math.floor(h/3))),trPx=a=>a>=30?10:(a>=24?8:6);
function btnFit(label,bw,area,hasIcon){
 const avail=bw-12,room=area-4;let first=3,fitsW=false;
 for(let i=0;i<4;i++)if(tw(label,LPX[i])<=avail){first=i;fitsW=true;break}
 if(!label){for(let k=0;hasIcon&&k<4;k++)if(IPX[k]<=room&&IPX[k]<=bw-8)return{lbl:3,lines:1,icon:k};return{lbl:3,lines:1,icon:-1}}
 for(let i=first;i<4;i++){
  const one=tw(label,LPX[i])<=avail,lines=one?1:2,lh=LH[i]*lines;
  for(let k=0;hasIcon&&k<4;k++){if(IPX[k]>bw-8)continue;if(lh+IH[k]+2<=room)return{lbl:i,lines,icon:k}}
  if(!hasIcon&&lh<=room)return{lbl:i,lines,icon:-1}}
 return{lbl:3,lines:1,icon:-1}}
function inlineTrack(d,b){const A=slArea(b.h),TR=trPx(A),KN=2*TR,m=Math.max(TR+1,Math.min(14,Math.floor(b.w/6))),L0=m*S,len=(b.w-2*m)*S,bot=Math.max(2,Math.floor((A-TR)/2)-2)*S;
 const mk=css=>{const i=document.createElement('i');i.style.cssText=css;d.appendChild(i)};
 mk(`background:rgba(0,0,0,.3);border-radius:999px;left:${L0}px;width:${len}px;bottom:${bot}px;height:${TR*S}px`);
 mk(`background:#fff;border-radius:999px;left:${L0}px;width:${len/2}px;bottom:${bot}px;height:${TR*S}px`);
 mk(`background:#fff;border-radius:50%;left:${L0+len/2-KN/2*S}px;bottom:${bot+(TR/2-KN/2)*S}px;width:${KN*S}px;height:${KN*S}px;box-shadow:0 0 0 ${S}px #0003`)}
// ---- Thermostat and value tiles: same rules as the device (fitValue / refreshThermo in ui.cpp) with sample values ----
const VPX=[24,18,16,14,12],VLH=[27,21,18,16,15];
function pickFont(t,from,maxW,maxH){for(let i=from;i<5;i++)if(VLH[i]<=maxH&&tw(t,VPX[i])<=maxW)return i;return -1}
function fitValue(area,ht,hs){for(const c of [[ht,hs],[ht,false],[false,false]])for(let v=0;v<5;v++)for(let sz=3;sz<=4;sz++){
 if(VPX[v]<VPX[sz])continue;if(VLH[v]+(c[0]?VLH[sz]:0)+(c[1]?VLH[sz]:0)<=area)return{ht:c[0],hs:c[1],vi:v,si:sz}}return{ht:false,hs:false,vi:4,si:4}}
const dk=(hex,n)=>{const v=parseInt((hex||'#4A90E2').slice(1),16);const f=1-n/255;return 'rgb('+[v>>16&255,v>>8&255,v&255].map(x=>Math.round(x*f)).join(',')+')'};
function tspan(d,txt,idx,css){const t=document.createElement('span');t.textContent=txt;
 t.style.cssText=`font-size:${VPX[idx]*S}px;line-height:${VLH[idx]*S}px;height:${VLH[idx]*S}px;${css}`;d.appendChild(t);return t}
function drawValue(d,b){
 d.style.background=dk(b.color,180);
 const bar=!!b.bar,barH=b.h>=60?8:6,res=bar?barH+14:0;
 const sample=72,unit=b.unit!==undefined?b.unit:'%',vt=(b.decimals!==undefined?sample.toFixed(b.decimals):String(sample))+(unit&&unit!='%'&&!unit.startsWith('°')?' ':'')+unit;
 let sub=b.subtitle||'';if(b.sub_entity){sub=sub?(sub.includes('{}')?sub.replace('{}','Charging'):sub+' Charging'):'Charging'}
 const f=fitValue(b.h-res-6,!!b.label,!!sub);
 d.style.padding=`0 ${6*S}px ${res*S}px`;
 const mw=(b.w-12)*S,wide=`width:${mw}px;max-width:${mw}px;`;
 if(f.ht)tspan(d,b.label,f.si,wide+'opacity:.8');
 let vi=f.vi;while(vi<4&&tw(vt,VPX[vi])>b.w-12)vi++;
 tspan(d,vt,vi,wide);
 if(f.hs)tspan(d,sub,f.si,wide+'opacity:.8');
 if(bar){const fr=Math.max(0,Math.min(1,(sample-(b.min!==undefined?b.min:0))/(((b.max!==undefined?b.max:100)-(b.min!==undefined?b.min:0))||1)));
  const mk=css=>{const i=document.createElement('i');i.style.cssText=css;d.appendChild(i)};
  const base=`border-radius:999px;left:${8*S}px;bottom:${6*S}px;height:${barH*S}px;`;
  mk(base+`background:rgba(0,0,0,.3);width:${(b.w-16)*S}px`);mk(base+`background:${b.color||'#4A90E2'};width:${(b.w-16)*S*fr}px`)}
}
function drawThermo(d,b){
 d.style.background='#23272b';d.style.justifyContent='flex-start';
 const u=b.unit!==undefined?b.unit:'°',F=isF(u),lo=b.min!==undefined?b.min:(F?50:7),hi=b.max!==undefined?b.max:(F?90:35),
  curV=Math.max(lo,Math.min(hi,F?70:21.5)),setV=Math.max(lo,Math.min(hi,F?72:22)),cur=curV+u,set=setV+u,status='Heating';
 const ctrlH=Math.max(24,Math.min(40,Math.floor(b.h*36/100))),cbw=Math.max(28,Math.min(48,Math.floor(b.w*22/100))),topH=b.h-ctrlH-8,top=topH>=30;
 const ab=(css,txt,idx,extra)=>{const t=tspan(d,txt,idx,'position:absolute;text-align:center;'+css+(extra||''));return t};
 const wide=`left:${6*S}px;width:${(b.w-12)*S}px;`;
 let line=b.label||'';if(line)line+=' - '+status;else line=status;
 const aIdx=topH>=44?3:4,hasA=top&&line.length;
 if(hasA)ab(wide+`top:${4*S}px;opacity:.8`,line,aIdx);
 if(top){const rt=4+(hasA?VLH[aIdx]+2:0),rb=topH;let bi=pickFont(cur,0,b.w-12,rb-rt);if(bi<0)bi=4;
  ab(wide+`top:${((rt+rb)/2-VLH[bi]/2)*S}px;color:#FF8A3D`,cur,bi)}
 const cw=b.w-2*cbw-16;let o1=top?'Set '+set:cur+' > '+set,ci=pickFont(o1,1,cw,ctrlH-2),ct=o1;
 if(ci<0||ci>3){ct=set;ci=pickFont(set,1,cw,ctrlH-2);if(ci<0)ci=4}
 ab(`left:${(cbw+8)*S}px;width:${cw*S}px;top:${(b.h-4-(ctrlH-18)/2-VLH[ci])*S}px`,ct,ci);
 for(const dir of [-1,1]){const x=document.createElement('div');x.textContent=dir<0?'−':'+';
  x.style.cssText=`position:absolute;${dir<0?'left':'right'}:${4*S}px;bottom:${4*S}px;width:${cbw*S}px;height:${ctrlH*S}px;background:#3A3F44;border-radius:${8*S}px;display:flex;align-items:center;justify-content:center;font-size:${(ctrlH>=30?18:14)*S}px;font-weight:700`;d.appendChild(x)}
}
function draw(){
 $('tabs').innerHTML='';
 L.pages.forEach((p,i)=>{const t=document.createElement('button');t.className='tab'+(i==pi?' on':'');t.textContent=p.name;t.onclick=()=>{pi=i;sel=null;draw()};$('tabs').appendChild(t)});
 const c=$('canvas');c.innerHTML='';
 const bs=L.pages[pi].buttons;
 bs.forEach((b,i)=>{
  // keep every element inside the screen area (older layouts could overhang it)
  b.w=Math.min(b.w,W);b.h=Math.min(b.h,H);b.x=Math.max(0,Math.min(W-b.w,b.x));b.y=Math.max(0,Math.min(H-b.h,b.y));
  const d=document.createElement('div');const sl=b.type=='slider';d.className='b'+(sl?' sl':'')+(sel===i?' sel':'');
  // Sizes below are the device's own (LVGL) sizes in screen pixels times S: button icon 24 px and label 18 px, slider caption
  // 14 px, card padding 8 px, 12 px slider track, 12 px corner radius. The device font is Montserrat; this page uses it if installed.
  d.style.cssText+=`left:${b.x*S}px;top:${b.y*S}px;width:${b.w*S}px;height:${b.h*S}px;background:${b.color||'#4A90E2'};border-radius:${12*S}px`;
  if(sl){
   d.style.padding=8*S+'px';
   const t=document.createElement('span');t.className='lbl';t.style.fontSize=14*S+'px';
   t.textContent=(b.label?b.label+'  ':'')+'50%';d.appendChild(t);
   // track (unfilled part), filled part up to 50 %, and the 20 px knob, like the LVGL slider (10 px track)
   const col=b.color||'#4A90E2',hz=b.w>=b.h,TR=10,KN=20;
   const bar=document.createElement('i');bar.style.background='rgba(255,255,255,.18)';bar.style.borderRadius='999px';
   const fill=document.createElement('i');fill.style.cssText=`background:${col};border-radius:999px`;
   const knob=document.createElement('i');knob.style.cssText=`background:${col};border-radius:50%;width:${KN*S}px;height:${KN*S}px;box-shadow:0 0 0 ${1*S}px #0003`;
   if(hz){const L0=14*S,len=(b.w-28)*S;
    bar.style.cssText+=`left:${L0}px;width:${len}px;bottom:${14*S}px;height:${TR*S}px`;
    fill.style.cssText+=`;left:${L0}px;width:${len/2}px;bottom:${14*S}px;height:${TR*S}px`;
    knob.style.left=(L0+len/2-KN/2*S)+'px';knob.style.bottom=((14+TR/2-KN/2)*S)+'px'}
   else{const len=Math.max(0,b.h-50)*S;
    bar.style.cssText+=`left:calc(50% - ${TR/2*S}px);bottom:${14*S}px;width:${TR*S}px;height:${len}px`;
    fill.style.cssText+=`;left:calc(50% - ${TR/2*S}px);bottom:${14*S}px;width:${TR*S}px;height:${len/2}px`;
    knob.style.left=`calc(50% - ${KN/2*S}px)`;knob.style.bottom=(14*S+len/2-KN/2*S)+'px'}
   d.appendChild(bar);d.appendChild(fill);d.appendChild(knob);
  }else if(b.type=='thermostat'){drawThermo(d,b)}else if(b.type=='value'){drawValue(d,b)}else{
   const ws=!!b.with_slider&&b.type!='camera';
   const sa=ws?slArea(b.h):0;d.style.padding='0 '+6*S+'px '+sa*S+'px';
   const ic=ICON_SVG[b.icon||(b.type=='camera'?'video':'')],txt=b.label||b.entity_id||'';
   const f=btnFit(txt,b.w,b.h-sa,!!ic);
   if(ic&&f.icon>=0){const s=document.createElement('span');s.innerHTML=ic;const v=s.firstChild;v.setAttribute('width',IPX[f.icon]*S);v.setAttribute('height',IPX[f.icon]*S);s.style.cssText='display:flex;max-width:none';d.appendChild(s)}
   const t=document.createElement('span');t.className='lbl'+(b.label?'':' ent');t.style.fontSize=LPX[f.lbl]*S+'px';t.textContent=txt;d.appendChild(t);
   if(f.lines>1||tw(txt,LPX[f.lbl])>b.w-12)t.style.cssText+=`;white-space:normal;display:-webkit-box;-webkit-box-orient:vertical;-webkit-line-clamp:${f.lines};line-clamp:${f.lines};overflow:hidden;width:${(b.w-12)*S}px;line-height:${LH[f.lbl]*S}px;max-height:${f.lines*LH[f.lbl]*S}px`;
   if(ws)inlineTrack(d,b);
  }
  d.onpointerdown=e=>{sel=i;drag(e,b,'move');showProps();markSel()};
  const h=document.createElement('div');h.className='h';h.onpointerdown=e=>{e.stopPropagation();sel=i;drag(e,b,'size')};
  d.appendChild(h);c.appendChild(d)});
 showProps();
}
function markSel(){[...$('canvas').children].forEach((d,i)=>d.classList.toggle('sel',i===sel))}
function drag(e,b,mode){
 e.preventDefault();const sx=e.clientX,sy=e.clientY,ox=b.x,oy=b.y,ow=b.w,oh=b.h,el=e.currentTarget.classList.contains('h')?e.currentTarget.parentNode:e.currentTarget;
 const bs=L.pages[pi].buttons,lk=mode=='move'?bs.map((x,i)=>x.linked===b.id?i:-1).filter(i=>i>=0):[],lo=lk.map(i=>[bs[i].x,bs[i].y]);
 const mv=ev=>{const dx=Math.round((ev.clientX-sx)/S/Q)*Q,dy=Math.round((ev.clientY-sy)/S/Q)*Q;
  if(mode=='move'){b.x=Math.max(0,Math.min(W-b.w,ox+dx));b.y=Math.max(0,Math.min(H-b.h,oy+dy))}
  else{b.w=Math.max(2*G,Math.min(W-b.x,ow+dx));b.h=Math.max(2*G,Math.min(H-b.y,oh+dy))}
  el.style.left=b.x*S+'px';el.style.top=b.y*S+'px';el.style.width=b.w*S+'px';el.style.height=b.h*S+'px';cellInfo(b);lk.forEach((i,n)=>{const t=bs[i];t.x=Math.max(0,Math.min(W-t.w,lo[n][0]+b.x-ox));t.y=Math.max(0,Math.min(H-t.h,lo[n][1]+b.y-oy));const e=$('canvas').children[i];e.style.left=t.x*S+'px';e.style.top=t.y*S+'px'})};
 const up=()=>{removeEventListener('pointermove',mv);removeEventListener('pointerup',up);if(mode=='size')draw()};
 addEventListener('pointermove',mv);addEventListener('pointerup',up);
}
const FIELDS=['label','icon','entity_id','action','color','attr','min','max','url'];
function cellInfo(b){
 $('cw').value=cells(b.w);$('ch').value=cells(b.h);$('cx').value=cells(b.x);$('cy').value=cells(b.y);
 $('sizeinfo').firstChild.textContent=cells(b.w)+' x '+cells(b.h)+' cells  ('+b.w+' x '+b.h+' px)';
}
function applyCells(){
 const b=L.pages[pi].buttons[sel];if(!b)return;
 const v=id=>Math.round(+$(id).value*G/Q)*Q;
 b.w=Math.max(2*G,Math.min(W,v('cw')));b.h=Math.max(2*G,Math.min(H,v('ch')));
 b.x=Math.max(0,Math.min(W-b.w,v('cx')));b.y=Math.max(0,Math.min(H-b.h,v('cy')));
 const el=$('canvas').children[sel];
 el.style.left=b.x*S+'px';el.style.top=b.y*S+'px';el.style.width=b.w*S+'px';el.style.height=b.h*S+'px';
 $('sizeinfo').firstChild.textContent=cells(b.w)+' x '+cells(b.h)+' cells  ('+b.w+' x '+b.h+' px)';
}
for(const id of['cw','ch','cx','cy'])$(id).onchange=applyCells;
const SLIDER_DOMAINS=['light','cover','fan','media_player','climate','number','input_number'];
const domainOf=b=>(b.entity_id||'').split('.')[0];
function updateSliderBox(b){
 const ok=SLIDER_DOMAINS.includes(domainOf(b));
 $('withslider').disabled=!ok;$('withslider').checked=!!b.with_slider;
 $('slnote').textContent=!b.entity_id?'Pick an entity first.':(ok?'The slider is part of this button: it grows taller and moves, resizes and deletes with it.':'No slider for this device type.');
}
// The slider is built into the button (b.with_slider): the button grows by 40 px (the bottom 34 px hold the slider).
$('withslider').onchange=()=>{
 const b=L.pages[pi].buttons[sel];if(!b)return;const SL=40;
 if($('withslider').checked){b.with_slider=true;if(b.y+b.h+SL>H)b.y=Math.max(0,H-b.h-SL);b.h=Math.min(H-b.y,b.h+SL)}
 else{delete b.with_slider;b.h=Math.max(2*G,b.h-SL)}
 draw();
};
// Older layouts have the auto-added slider as a separate element with "linked" = the button's id: fold it into the button.
function mergeLinked(l){l.pages.forEach(p=>{const bs=p.buttons;
 bs.filter(s=>s.type=='slider'&&s.linked).forEach(s=>{const t=bs.find(x=>x.id===s.linked&&x.type!='slider');if(!t)return;
  t.with_slider=true;if(s.attr)t.slider_attr=s.attr;
  t.h=s.y>=t.y+t.h-5?s.y+s.h-t.y:t.h+40;s.merged_=1});
 p.buttons=bs.filter(x=>!x.merged_)})}
function showProps(){
 const b=sel!=null?L.pages[pi].buttons[sel]:null;$('props').style.display=b?'block':'none';if(!b)return;
 const sl=b.type=='slider',cam=b.type=='camera',th=b.type=='thermostat',val=b.type=='value';$('btnprops').style.display=(sl||th||val)?'none':'block';$('thprops').style.display=th?'block':'none';$('valprops').style.display=val?'block':'none';
 for(const [id,key] of EXTRA)$(id).value=b[key]!==undefined?b[key]:'';if(val)$('bar').checked=!!b.bar;if(th){thermoNotes(b);$('thalf').checked=!!b.half_step}$('slprops').style.display=sl?'block':'none';
 $('camprops').style.display=cam?'block':'none';if(cam)$('fullbright').checked=!!b.full_brightness;$('actwrap').style.display=cam?'none':'block';$('slwrap').style.display=cam?'none':'block';
 for(const k of FIELDS)$(k).value=b[k]!==undefined?b[k]:(k=='color'?'#4A90E2':'');
 cellInfo(b);
 if(!sl&&!cam&&!th&&!val)updateSliderBox(b);
}
for(const k of FIELDS)$(k).oninput=()=>{
 const b=L.pages[pi].buttons[sel];
 if((k=='min'||k=='max')){if($(k).value==='')delete b[k];else b[k]=+$(k).value}else b[k]=$(k).value;
 const d=$('canvas').children[sel];
 if(k=='label'||k=='entity_id'){if(b.type!='slider'){draw();return}const l=d.querySelector('.lbl');if(l){l.textContent=(b.label?b.label+'  ':'')+'50%';l.classList.remove('ent')}}
 if(k=='icon'){draw();return}
 if(b.type=='button'){if(k=='entity_id')updateSliderBox(b)}
 if(k=='color'){draw();return}};
// Fields of the thermostat and value tiles: [input id, layout key]. Blank removes the key (the default applies).
const EXTRA=[['tunit','unit'],['tmin','min'],['tmax','max'],['vattr','attr'],['subtitle','subtitle'],['sub_entity','sub_entity'],['sub_attr','sub_attr'],['vunit','unit'],['decimals','decimals'],['vmin','min'],['vmax','max'],['vaction','action'],['action_entity','action_entity']];
for(const [id,key] of EXTRA)$(id).oninput=()=>{const b=L.pages[pi].buttons[sel];if(!b)return;const v=$(id).value;
 if(v==='')delete b[key];else b[key]=$(id).type=='number'?+v:v;draw()};
// Typical thermostat settings: [unit, min, max, step]. US thermostats use Fahrenheit in whole degrees (about 50 to 90).
const TPRESET={F1:['°F',60,85,0],F2:['°F',50,90,0],F3:['°F',60,85,1],C1:['°C',16,28,1],C2:['°C',10,30,1]};
const isF=u=>/f/i.test(u||'');
$('tpreset').onchange=()=>{const b=L.pages[pi].buttons[sel];if(!b)return;const k=$('tpreset').value,t=TPRESET[k];
 if(t){b.unit=t[0];b.min=t[1];b.max=t[2];if(t[3])b.half_step=true;else delete b.half_step;delete b.step}else if(k=='D'){delete b.unit;delete b.min;delete b.max;delete b.step;delete b.half_step}
 $('tpreset').value='';showProps();draw()};
function thermoNotes(b){const f=isF(b.unit);
 $('limnote').textContent=f?'(blank = from the thermostat, else 50 to 90)':'(blank = from the thermostat, else 7 to 35)';
 $('tmin').placeholder=f?'50':'7';$('tmax').placeholder=f?'90':'35'}
$('thalf').onchange=()=>{const b=L.pages[pi].buttons[sel];if(!b)return;delete b.step;if($('thalf').checked)b.half_step=true;else delete b.half_step}
$('bar').onchange=()=>{const b=L.pages[pi].buttons[sel];if(!b)return;if($('bar').checked)b.bar=true;else delete b.bar;draw()};
$('addth').onclick=()=>addW({type:'thermostat',label:'Thermostat',x:20,y:20,w:160,h:100,color:'#4A90E2'});
$('addval').onclick=()=>addW({type:'value',label:'Title',x:20,y:20,w:140,h:80,color:'#4CAF50'});
$('add').onclick=()=>addW({type:'button',label:'New',icon:'power',x:20,y:20,w:140,h:80,action:'toggle'});
$('fullbright').onchange=()=>{const b=L.pages[pi].buttons[sel];if(!b)return;if($('fullbright').checked)b.full_brightness=true;else delete b.full_brightness};
$('addcam').onclick=()=>addW({type:'camera',label:'Camera',icon:'video',x:20,y:20,w:140,h:80,color:'#8E6BBF'});
$('addsl').onclick=()=>addW({type:'slider',label:'Brightness',x:20,y:20,w:200,h:60});
function addW(o){const bs=L.pages[pi].buttons;bs.push(Object.assign({id:'b'+Date.now(),entity_id:'',color:'#4A90E2'},o));sel=bs.length-1;draw()}
$('del').onclick=()=>{const bs=L.pages[pi].buttons,b=bs[sel];bs.splice(sel,1);for(let i=bs.length-1;i>=0;i--)if(bs[i].linked===b.id)bs.splice(i,1);sel=null;draw()};
$('addpage').onclick=()=>{L.pages.push({name:'Page '+(L.pages.length+1),buttons:[]});pi=L.pages.length-1;sel=null;draw()};
$('renpage').onclick=()=>{const n=prompt('Page name',L.pages[pi].name);if(n){L.pages[pi].name=n;draw()}};
$('delpage').onclick=()=>{if(L.pages.length>1&&confirm('Delete page?')){L.pages.splice(pi,1);pi=0;sel=null;draw()}};
$('save').onclick=async()=>{const r=await fetch('/api/layout?o='+orient,{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify(L)});
 $('msg').textContent=r.ok?'Saved. (Applied now if it is the active orientation.)':'Save failed: '+await r.text()};
</script></body></html>)HTML";

static const char SETTINGS_HTML[] PROGMEM = R"HTML(<!doctype html>
<html><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>Bedside settings</title>
<style>body{font:15px system-ui,sans-serif;background:#16181b;color:#e6e8ea;padding:14px;max-width:420px}
label{display:block;margin:10px 0 3px;color:#9aa}input,select,button{width:100%;box-sizing:border-box;padding:8px;background:#23262a;color:#eee;border:1px solid #444;border-radius:6px}
a{color:#7ab}</style></head><body>
<h3>Settings &nbsp; <small><a href="/">Layout</a> &middot; <a href="/update">Update</a></small></h3>
<h4>Wi-Fi networks</h4>
<div id="wcur"><small>Loading...</small></div>
<table id="wlist" style="width:100%;border-collapse:collapse"></table>
<button id="wscan" type="button">Scan for networks</button>
<div id="wscanres"></div>
<label style="margin-top:14px">Add a network manually (it can be out of range right now)</label>
<input id="wssid" placeholder="Network name (SSID)" autocomplete="off">
<input id="wpass" type="password" placeholder="Password (empty for an open network)" style="margin-top:6px" autocomplete="new-password">
<button id="wadd" type="button" style="margin-top:6px">Save network</button>
<small>The device joins the saved network with the highest priority that is in range. Saved passwords are never shown; use "Password" to replace one.</small>
<hr style="margin:18px 0">
<form id="f">
<h4>Home Assistant, local address (tried first)</h4>
<label>Host</label><input name="ha_host" placeholder="homeassistant.local or 192.168.1.10">
<label>Port</label><input name="ha_port" type="number" value="8123">
<label><input type="checkbox" name="ha_tls" style="width:auto"> Use TLS (wss)</label>
<h4>External address (fallback when local is unreachable, optional)</h4>
<label>Host</label><input name="ha_ext_host" placeholder="myname.duckdns.org or xxxx.ui.nabu.casa">
<label>Port</label><input name="ha_ext_port" type="number" value="443">
<label><input type="checkbox" name="ha_ext_tls" style="width:auto" checked> Use TLS (wss)</label>
<h4>Screen rotation</h4>
<label>Rotate the display (restarts; portrait has its own layout)</label>
<select name="rotation"><option value="0">0 (landscape, default)</option><option value="1">90 clockwise (portrait)</option><option value="2">180 (landscape upside down)</option><option value="3">90 counter-clockwise (portrait)</option></select>
<h4>Screen brightness range (used by the swipe-down slider)</h4>
<label>Minimum % (5 to 90)</label><input name="bright_min" type="number" min="5" max="90" value="10">
<label>Maximum % (at least 10 above minimum, up to 100)</label><input name="bright_max" type="number" min="15" max="100" value="100">
<h4>Automatic brightness (ambient light sensor, optional)</h4>
<label><input type="checkbox" name="amb_on" style="width:auto"> Set the screen brightness from a light sensor on an ADC pin</label>
<label>Sensor GPIO <small>(10 = header pin IO10, ADC1; pins 11 to 20 are ADC2 and do not work reliably with Wi-Fi)</small></label><input name="amb_pin" type="number" min="1" max="48" value="10">
<label>Percentage points above the ambient level <small>(-50 to 100; brightness = ambient + this, kept inside the limits above)</small></label><input name="amb_offset" type="number" min="-50" max="100" value="20">
<label>Raw reading in the dark <small>(0 to 4095)</small></label><input name="amb_dark" type="number" min="0" max="4095" value="0">
<label>Raw reading in bright light <small>(a photoresistor divider that falls with light: put the larger number in "dark")</small></label><input name="amb_bright" type="number" min="0" max="4095" value="4095">
<div id="amblive" style="margin:8px 0;padding:6px;background:#23262a;border-radius:6px"><small>Sensor reading: loading...</small></div>
<button type="button" id="ambdark">Use the current reading as "dark"</button>
<button type="button" id="ambbright">Use the current reading as "bright"</button>
<small>Cover the sensor (or switch the light off) and press "dark", then point it at normal daylight or switch the lights on and press "bright", then Save. If the sensor is off or not usable, the manual brightness (swipe down from the top) is used. With the sensor on, that slider sets the offset above the ambient level instead.</small>
<label>Long-lived access token (leave blank to keep)</label><input name="ha_token" type="password">
<button type="submit" style="margin-top:14px;background:#2d7a3e">Save &amp; restart</button>
</form><div id="msg"></div>
<hr style="margin:18px 0">
<h4>Maintenance</h4>
<button type="button" id="reboot">Reboot device</button>
<small>Restarts the device. Nothing is erased.</small>
<button type="button" id="freset" style="margin-top:14px;background:#a32727">Factory reset...</button>
<small>Erases saved Wi-Fi networks, the Home Assistant token and addresses, the web password and both layouts, then restarts into setup mode (Wi-Fi "Bedside-Setup"). You are asked to confirm twice.</small>
<div id="mmsg"></div>
<script>

const $=id=>document.getElementById(id);
async function api(path,body){const r=await fetch(path,body===undefined?{}:{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify(body)});
 if(!r.ok)throw new Error(await r.text()||('HTTP '+r.status));return r}
async function loadWifi(){
 const j=await (await api('/api/wifi')).json();
 $('wcur').innerHTML=j.connected?('Connected to <b></b> ('+j.ip+')'):'Not connected to Wi-Fi (setup mode, '+j.ip+')';
 if(j.connected)$('wcur').querySelector('b').textContent=j.connected;
 const t=$('wlist');t.innerHTML='';
 j.networks.forEach((n,i)=>{
  const tr=t.insertRow();tr.style.borderBottom='1px solid #333';
  const c=tr.insertCell();c.style.padding='6px 0';c.textContent=(i+1)+'. '+n.ssid+(n.ssid===j.connected?'  (connected)':'');
  const a=tr.insertCell();a.style.whiteSpace='nowrap';a.style.textAlign='right';
  const mk=(txt,fn)=>{const b=document.createElement('button');b.type='button';b.textContent=txt;b.style.cssText='width:auto;margin:2px;padding:4px 8px';b.onclick=async()=>{try{await fn();loadWifi()}catch(e){alert(e.message)}};a.appendChild(b)};
  if(i>0)mk('\u25B2',()=>api('/api/wifi/move',{ssid:n.ssid,dir:-1}));
  if(i<j.networks.length-1)mk('\u25BC',()=>api('/api/wifi/move',{ssid:n.ssid,dir:1}));
  mk('Password',async()=>{const p=prompt('New password for '+n.ssid+' (8 to 63 characters, empty = open network)');if(p===null)return;
   if(!p&&!confirm('Save '+n.ssid+' as an open network (no password)?'))return;
   await api('/api/wifi/save',{ssid:n.ssid,pass:p})});
  mk('Use now',async()=>{if(!confirm('Switch to '+n.ssid+' and restart the device?'))return;await api('/api/wifi/use',{ssid:n.ssid});$('wcur').textContent='Restarting...'});
  mk('Delete',async()=>{if(confirm('Forget '+n.ssid+'?'))await api('/api/wifi/delete',{ssid:n.ssid})});
 });
}
$('wscan').onclick=async()=>{
 $('wscanres').textContent='Scanning (takes a few seconds)...';
 try{const l=await (await api('/api/wifi/scan')).json();const box=$('wscanres');box.innerHTML='';
  if(!l.length)box.textContent='No networks found.';
  l.forEach(n=>{const d=document.createElement('div');d.style.cssText='display:flex;justify-content:space-between;align-items:center;padding:4px 0';
   const s=document.createElement('span');s.textContent=n.ssid+'  '+n.rssi+' dBm'+(n.open?'':'  (secured)')+(n.saved?'  (saved)':'');d.appendChild(s);
   const b=document.createElement('button');b.type='button';b.style.cssText='width:auto;margin:0;padding:4px 10px';b.textContent=n.saved?'Update':'Add';
   b.onclick=async()=>{let p='';if(!n.open){p=prompt('Password for '+n.ssid);if(p===null)return}
    try{await api('/api/wifi/save',{ssid:n.ssid,pass:p});loadWifi();b.textContent='Saved'}catch(e){alert(e.message)}};
   d.appendChild(b);box.appendChild(d)})}catch(e){$('wscanres').textContent='Scan failed: '+e.message}};
$('wadd').onclick=async()=>{try{await api('/api/wifi/save',{ssid:$('wssid').value.trim(),pass:$('wpass').value});$('wssid').value='';$('wpass').value='';loadWifi()}catch(e){alert(e.message)}};
loadWifi();
$('reboot').onclick=async()=>{if(!confirm('Reboot the device now?'))return;
 try{await api('/api/reboot',{})}catch(e){}$('mmsg').textContent='Rebooting... reload this page in about 20 seconds.'};
$('freset').onclick=async()=>{
 if(!confirm('FACTORY RESET\n\nThis erases ALL saved settings: Wi-Fi networks, Home Assistant token and addresses, the web password and every layout.\n\nContinue?'))return;
 const w=prompt('Second confirmation: type RESET (capital letters) to erase everything.');
 if(w!=='RESET'){$('mmsg').textContent='Factory reset cancelled.';return}
 try{await api('/api/factory-reset',{})}catch(e){}
 $('mmsg').textContent='Erased. The device is restarting into setup mode: join Wi-Fi "Bedside-Setup" and open http://192.168.4.1/settings. The new web password is on the device screen under the gear, About.'};
const f=document.getElementById('f');
let ambRaw=-1;
async function ambPoll(){try{const j=await (await fetch('/api/ambient')).json();ambRaw=j.raw;
 $('amblive').firstChild.textContent=!j.enabled?'Sensor is switched off (tick the box, Save, and wait for the restart).':!j.active?'Sensor enabled but no reading: check the pin number (it must be an ADC pin).':'Sensor reading: raw '+j.raw+' of 4095 = ambient '+j.pct+' %, wanted brightness '+j.target+' %, screen now '+j.brightness+' %'}catch(e){}}
setInterval(ambPoll,1500);ambPoll();
$('ambdark').onclick=()=>{if(ambRaw>=0)f.elements['amb_dark'].value=ambRaw};
$('ambbright').onclick=()=>{if(ambRaw>=0)f.elements['amb_bright'].value=ambRaw};
fetch('/api/config').then(r=>r.json()).then(j=>{for(const k in j){const e=f.elements[k];if(!e)continue;if(e.type=='checkbox')e.checked=j[k];else e.value=j[k]}});
f.onsubmit=async e=>{e.preventDefault();const o={};for(const el of f.elements){if(!el.name)continue;o[el.name]=el.type=='checkbox'?el.checked:(el.type=='number'||el.name=='rotation')?+el.value:el.value}
 const r=await fetch('/api/config',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify(o)});
 document.getElementById('msg').textContent=r.ok?'Saved'+(o.rotation!==undefined?' (screen rotation '+['0','90 clockwise','180','90 counter-clockwise'][o.rotation]+')':'')+'. Device is restarting, the screen changes when it is back...':'Save failed'};
</script></body></html>)HTML";

static const char UPDATE_HTML[] PROGMEM = R"HTML(<!doctype html>
<html><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>Bedside update</title>
<style>body{font:15px system-ui,sans-serif;background:#16181b;color:#e6e8ea;padding:14px;max-width:420px}
input,button{width:100%;box-sizing:border-box;padding:8px;margin-top:10px;background:#23262a;color:#eee;border:1px solid #444;border-radius:6px}a{color:#7ab}</style></head><body>
<h3>Firmware update &nbsp; <small><a href="/">Layout</a></small></h3>
<p>Running: <b id="ver">...</b></p>
<h4 style="margin-bottom:4px">Update from GitHub</h4>
<button id="chk" style="background:#2b4a7a">Check for a new version</button>
<div id="chkres" style="margin-top:6px"></div>
<button id="inst" style="display:none;background:#2d7a3e">Install</button>
<hr style="margin:18px 0;border-color:#333">
<h4 style="margin-bottom:4px">Or upload a file</h4>
<p>Upload the <code>*-ota.bin</code> file from a GitHub release (not the <code>-full.bin</code>). The device shows the same progress on its screen and reboots when done.</p>
<input type="file" id="f" accept=".bin"><button id="go" style="background:#2d7a3e">Upload &amp; install</button>
<progress id="p" value="0" max="100" style="width:100%;margin-top:10px"></progress>
<div id="stage" style="font-weight:600;margin-top:4px"></div><div id="msg"></div>
<script>
const $=id=>document.getElementById(id);
fetch('/api/version').then(r=>r.text()).then(v=>{$('ver').textContent='v'+v;window.oldVer=v});
const stage=(t,cls)=>{$('stage').textContent=t;$('stage').style.color=cls=='bad'?'#ff5252':cls=='ok'?'#2ed39a':'#e6e8ea'};
function waitForReboot(){
 stage('Rebooting... waiting for the device to come back');$('p').removeAttribute('value');
 let tries=0,wentDown=false;
 const t=setInterval(async()=>{tries++;
  try{const r=await fetch('/api/version',{cache:'no-store'});
   if(r.ok){const v=await r.text();if(wentDown||tries>6){clearInterval(t);$('p').value=100;stage('Done. Device is back on v'+v+(window.oldVer&&v!=window.oldVer?' (updated from v'+window.oldVer+')':''),'ok');$('ver').textContent='v'+v}}
  }catch(e){wentDown=true}
  if(tries>60){clearInterval(t);stage('The device has not come back after 2 minutes. Check its screen.','bad')}},2000);
}
$('chk').onclick=async()=>{$('chkres').textContent='Checking GitHub...';$('inst').style.display='none';
 try{const j=await (await fetch('/api/ota/check')).json();
  if(!j.latest)$('chkres').textContent='Could not reach GitHub (the device needs internet, and the repository must be public).';
  else if(j.newer){$('chkres').textContent='New version '+j.latest+' available (you have v'+j.current+').';$('inst').textContent='Install '+j.latest;$('inst').style.display='block'}
  else $('chkres').textContent='Up to date (latest is '+j.latest+', you have v'+j.current+').';
 }catch(e){$('chkres').textContent='Check failed: '+e}};
$('inst').onclick=async()=>{if(!confirm('Download and install the latest release now? The device reboots when it is done.'))return;
 $('inst').disabled=true;$('chk').disabled=true;$('go').disabled=true;stage('Starting...');
 try{await fetch('/api/ota/install',{method:'POST'})}catch(e){}
 let fails=0;
 const t=setInterval(async()=>{
  try{const s=await (await fetch('/api/ota/status',{cache:'no-store'})).json();fails=0;
   if(s.error){clearInterval(t);stage('Install failed','bad');$('msg').textContent=s.error;$('inst').disabled=false;$('chk').disabled=false;$('go').disabled=false;return}
   if(s.pct>=0)$('p').value=s.pct;else $('p').removeAttribute('value');
   stage(s.phase+(s.pct>=0?' '+s.pct+'%':''));
   if(s.phase=='Rebooting'){clearInterval(t);waitForReboot()}
  }catch(e){fails++;if(fails>=3){clearInterval(t);waitForReboot()}}},700);
};
$('go').onclick=()=>{const f=$('f').files[0];if(!f)return;$('go').disabled=true;$('msg').textContent='';
 const x=new XMLHttpRequest(),fd=new FormData();fd.append('firmware',f);
 stage('Uploading 0%');
 x.upload.onprogress=e=>{if(!e.lengthComputable)return;const p=e.loaded/e.total*100;$('p').value=p;stage('Uploading and writing '+Math.round(p)+'%')};
 x.upload.onload=()=>stage('Verifying the image...');
 x.onload=()=>{if(x.status==200){stage('Installed. Rebooting...','ok');waitForReboot()}else{$('go').disabled=false;stage('Install failed','bad');$('msg').textContent=x.responseText}};
 x.onerror=()=>{stage('Connection lost during upload. The device may be rebooting; checking...','bad');waitForReboot()};
 x.open('POST','/update');x.send(fd)};
</script></body></html>)HTML";
