'use strict';
const root=byId('experience'), dive=byId('dive'),auto=byId('auto'),clean=byId('clean'),map=byId('map');
const rail=$('.rail'),chapters=all('section'),stops=[0,240,1100,4000],names=['日光带','暮光带','午夜带','深渊'];
let pos=0,holding=false,startedAt=0,running=false,transition=null,readNext=0,arrival=false,scene=0,mutedView=false;
let elapsed=0,priorTime=0,drawTime=0,pausedBy=false,grab=null,endedOnPress=false;
const use=(btn,i)=>btn.querySelector('use').setAttribute('href','#'+i);
const atEnd=()=>pos>=2.9999;
const zone=p=>{let k=clamp(Math.floor(p),0,2);return Math.round(stops[k]+(p-k)*(stops[k+1]-stops[k]))};
function transportUI(){
 const done=atEnd();
 auto.querySelector('span').textContent=done?'重新下潜':running?'暂停下潜':'自动下潜';
 use(auto,done?'again':running?'pause':'play');
 use(dive,done?'again':running?'pause':'touch');
 byId('diveText').textContent=done?'回到海面':running?'点击暂停':holding?'松开停留':'按住下潜';
 dive.setAttribute('aria-label',done?'回到海面':running?'暂停下潜':'按住下潜，松开停留');
 root.classList.toggle('moving',running||holding)
}
function setInterface(p){
 const i=Math.round(p);
 if(scene!==i){
  scene=i;root.dataset.stop=i;
  byId('zone').textContent=names[i];
  all('[data-index]').forEach(btn=>{btn.classList.toggle('active',+btn.dataset.index===i);if(+btn.dataset.index===i)btn.setAttribute('aria-current','step');else btn.removeAttribute('aria-current')});
 }
 byId('depth').querySelector('span').textContent=zone(p);
 rail.style.setProperty('--pos',p*100/3+'%');
 $('.track').style.strokeDashoffset=100-100*p/3;
 chapters.forEach((el,j)=>{
  const opacity=(1-smooth((Math.abs(p-j)-.17)/.29))*(j===3?smooth((p-2.85)/.15):1);
  const invisible=opacity<.008;
  if(el.hidden!==invisible)el.hidden=invisible;
  if(!invisible){el.style.opacity=opacity;el.style.transform='translateY(calc(-50% + '+(j-p)*92+'px))'}
 });
 if(ac&&pressure)pressure.frequency.setTargetAtTime(4500-2600*p/3,ac.currentTime,.28);
 if(atEnd()&&!arrival){
  arrival=true;holding=false;running=false;transition=null;
  transportUI();refreshNotes();answer()
 }else if(!atEnd()&&arrival){
  arrival=false;endCall();transportUI()
 }
}
function travel(to,autoAfter=false,seconds=null){
 firstSound();holding=false;running=false;grab=null;
 if(to===3&&atEnd()){answer();return}
 if(transition||arrival)endCall();
 const diff=Math.abs(pos-to);
 transition={start:pos,dest:to,elapsed:0,len:seconds??(reduced?.35:Math.max(.6,1.24*diff)),autoAfter};
 if(!autoAfter&&to<3)ping(to);
 transportUI()
}
function cruise(flag){
 firstSound();
 holding=false;transition=null;running=flag;
 if(running&&atEnd()){travel(0,true);return}
 readNext=pos<.01?1.8:0;
 transportUI()
}
auto.onclick=()=>cruise(!running);
function hold(e){
 if(holding||map.open)return;
 if(e&&e.button!==0)return;
 if(e)dive.setPointerCapture(e.pointerId);
 firstSound();
 if(running){cruise(false);return}
 if(atEnd()){travel(0);return}
 startedAt=performance.now();transition=null;holding=true;transportUI()
}
function release(cancel=false){
 if(!holding)return;
 holding=false;transportUI();
 if(performance.now()-startedAt<280&&!cancel)travel(Math.min(3,Math.floor(pos+.05)+1))
}
dive.onpointerdown=hold;dive.onpointerup=()=>release();
dive.onlostpointercapture=()=>release(true);dive.oncontextmenu=e=>e.preventDefault();
dive.onclick=e=>{if(!e.detail&&!e.pointerType){if(running)cruise(false);else travel(atEnd()?0:Math.min(3,Math.floor(pos+.003)+1))}};
function cleanView(v){
 mutedView=v;root.classList.toggle('clean',v);
 clean.setAttribute('aria-pressed',v);clean.title=v?'显示界面':'隐藏界面';clean.setAttribute('aria-label',clean.title);
 use(clean,v?'return':'hide');all('.chrome').forEach(el=>el.inert=v);
}
clean.onclick=()=>cleanView(!mutedView);
byId('brand').onclick=()=>travel(0);
byId('menu').onclick=()=>{
 release(true);pausedBy=running;running=false;transportUI();refreshNotes();
 map.showModal();
};
byId('close').onclick=()=>map.close();
map.addEventListener('click',e=>{if(e.target===map)map.close()});
map.addEventListener('close',()=>{if(pausedBy)cruise(true);pausedBy=false});
all('[data-index]').forEach(b=>b.onclick=()=>{
 pausedBy=false;
 if(map.open)map.close();
 travel(+b.dataset.index)
});
let lastWheel=0;
addEventListener('wheel',e=>{
 if(map.open||e.ctrlKey||Math.abs(e.deltaY)<6)return;
 if(performance.now()-lastWheel<850)return;
 lastWheel=performance.now();travel(clamp(scene+Math.sign(e.deltaY),0,3))
},{passive:true});
addEventListener('keydown',e=>{
 if(map.open||e.metaKey||e.altKey||e.ctrlKey)return;
 if(e.key==='Escape'){if(mutedView)cleanView(false);else if(running)cruise(false)}
 if(e.code==='Space'&&(document.activeElement===document.body||document.activeElement===dive)){
  e.preventDefault();if(!e.repeat)hold()
 }else if(e.key==='ArrowDown'||e.key==='ArrowUp'){
  e.preventDefault();travel(clamp(scene+(e.key==='ArrowDown'?1:-1),0,3))
 }
});
addEventListener('keyup',e=>{if(e.code==='Space'){release();if(document.activeElement===dive)e.preventDefault()}});
addEventListener('blur',()=>release(true));
function tap(e,big){
 const now=performance.now(),x=e.clientX,y=e.clientY;
 if(!big&&(!grab||grab.id!==e.pointerId||Math.hypot(x-grab.x,y-grab.y)<13||now-grab.t<36))return;
 const play=big||now-grab.note>130;
 grab={id:e.pointerId,x,y,t:now,note:play?now:grab.note};
 pulseAt(x,y,big);
 if(play)remember(x/W,y/H)
}
surface.onpointerdown=e=>{
 if(e.button!==0)return;
 surface.setPointerCapture(e.pointerId);firstSound();tap(e,true)
};
surface.onpointermove=e=>{if(grab)tap(e,false)};
surface.onlostpointercapture=()=>grab=null;
surface.oncontextmenu=e=>e.preventDefault();
root.addEventListener('pointermove',e=>{if(reduced)return;aimX=e.clientX/W-.5;aimY=e.clientY/H-.5});
document.addEventListener('visibilitychange',()=>{
 if(document.hidden){release(true);films.forEach(v=>{v.pause();delete v.dataset.blocked});if(ac)ac.suspend().catch(()=>{});score.pause()}
 else if(enabled){firstSound();score.play().catch(()=>{})}
});
function tick(ts){
 requestAnimationFrame(tick);
 if(document.hidden||ts-drawTime<1000/(reduced&&!holding&&!running&&!transition&&!waves.length?12:36))return;
 let dt=clamp((ts-drawTime)*.001,0,.46);drawTime=ts;
 elapsed+=dt;
 const before=pos;
 if(!map.open){
  if(transition){
   let tr=transition;
   tr.elapsed+=dt;
   pos=tr.start+(tr.dest-tr.start)*smooth(tr.elapsed/tr.len);
   if(tr.elapsed>=tr.len){pos=tr.dest;transition=null;if(tr.autoAfter)cruise(true)}
  }else if(holding||running){
   if(readNext>0&&running)readNext-=dt;
   else{
    const speed=holding?.196:.111,dist=Math.abs(Math.round(pos)-pos);
    let next=Math.min(Math.floor(pos)+1,3);
    pos=Math.min(next,pos+dt*speed*(.62+smooth(dist/.42)*1.27));
    if(pos===next&&pos<3){ping(pos);if(running)readNext=3.6}
   }
  }
 }
 swirl+=((pos-before)/Math.max(.01,dt)-swirl)*.22;
 if(pos!==before)setInterface(pos);
 paint(elapsed,dt,pos)
}
transportUI();setInterface(0);paint(0,0,0);
requestAnimationFrame(tick)
// Some mobile browsers grant audio playback on touch release.
addEventListener('pointerup',()=>{
 if(enabled&&!document.hidden){
  if(ac&&ac.state!=='running')ac.resume().catch(()=>{});
  if(score.paused)score.play().catch(()=>{});
 }
 if(!reduced)films.forEach(v=>{if(v.dataset.blocked&&v.paused&&!v.error)v.play().catch(()=>{})});
});
