'use strict';
const $=s=>document.querySelector(s), all=s=>[...document.querySelectorAll(s)], byId=s=>document.getElementById(s);
const clamp=(x,a=0,b=1)=>Math.min(b,Math.max(a,x)), smooth=x=>clamp(x)**2*(3-2*clamp(x)), TAU=Math.PI*2;
const reduced=matchMedia('(prefers-reduced-motion: reduce)').matches;
const score=byId('score'), sound=byId('music'), repeat=byId('listen');
let ac,master,toneBus,scoreBus,whaleBuffer,callSource,pressure,verb;
let enabled=false,userMuted=false,heldNotes=[],replay=[],replaying=false,clearTimer;
function message(txt,ms=2050){
 const el=byId('feedback');el.textContent=txt;el.classList.add('live');
 clearTimeout(clearTimer);clearTimer=setTimeout(()=>el.classList.remove('live'),ms)
}
function unlock(){
 if(!ac){
  ac=new(window.AudioContext||window.webkitAudioContext)();
  master=ac.createGain();master.gain.value=0;
  const lim=ac.createDynamicsCompressor();
  lim.threshold.value=-17;lim.knee.value=12;lim.ratio.value=4;
  master.connect(lim);lim.connect(ac.destination);
  toneBus=ac.createGain();toneBus.connect(master);
  pressure=ac.createBiquadFilter();pressure.type='lowpass';pressure.Q.value=.31;pressure.frequency.value=3900;
  scoreBus=ac.createGain();scoreBus.gain.value=.68;
  ac.createMediaElementSource(score).connect(pressure);pressure.connect(scoreBus);scoreBus.connect(master);
  const ir=ac.createBuffer(2,Math.round(ac.sampleRate*3.3),ac.sampleRate);
  for(let i=0;i<2;i++){
   const ch=ir.getChannelData(i);
   for(let j=840;j<ch.length;j++)ch[j]=(Math.random()*2-1)*(1-j/ch.length)**4.5;
  }
  verb=ac.createConvolver();verb.buffer=ir;
  const wet=ac.createGain();wet.gain.value=.46;
  toneBus.connect(verb);verb.connect(wet);wet.connect(master);
  fetch('call.mp3').then(r=>r.arrayBuffer()).then(data=>ac.decodeAudioData(data)).then(b=>whaleBuffer=b).catch(()=>{});
 }
 if(ac.state!=='running')ac.resume().catch(()=>{});
}
function audioChange(value){
 try{
  if(value)unlock();
  enabled=value;
  if(ac)master.gain.setTargetAtTime(value?.95:0,ac.currentTime,.065);
  if(value)score.play().catch(()=>{});
  else{setTimeout(()=>{if(!enabled)score.pause()},400);endCall()}
 }catch{enabled=false;message('声音未能开启，仍可继续下潜')}
 sound.setAttribute('aria-pressed',enabled);
 byId('audioText').textContent=enabled?'声音已开':'开启声音'
}
function firstSound(){
 if(!userMuted&&!enabled)audioChange(true);
 else if(enabled&&ac&&ac.state!=='running')unlock();
}
sound.onclick=()=>{
 userMuted=enabled;audioChange(!enabled);
 if(enabled&&atEnd())answer();
};
function tone(n,volume=.83,returning=false){
 if(!enabled||!ac)return;
 const midi=[50,53,55,57,60,62,65,67,69,72,74,77][n];
 const freq=440*Math.pow(2,(midi-69)/12);
 const output=ac.createStereoPanner?ac.createStereoPanner():ac.createGain();
 if(output.pan)output.pan.value=(n-5.5)*.088;
 output.connect(toneBus);
 const now=ac.currentTime;
 const voices=returning?[[.5,.098,2.8],[1,.13,3.8],[1.002,.06,3.5],[2.006,.028,1.7],[3.002,.015,1.31],[1,.031,2.5,.38],[1.5,.016,2,.82]]:
 [[1,.148,2.5],[1.003,.043,2.1],[2.008,.051,.99],[3.01,.016,.46],[.501,.03,1.6],[1,.032,1.8,.325]];
 for(let [part,mag,decay,delay] of voices){
   const st=now+(delay||0),o=ac.createOscillator(),a=ac.createGain();
   o.frequency.setValueAtTime(freq*part*(returning?.988:1.008),st);
   o.frequency.exponentialRampToValueAtTime(freq*part,st+.117);
   a.gain.setValueAtTime(.00001,st);
   a.gain.exponentialRampToValueAtTime(mag*volume,st+(returning?.071:.014));
   a.gain.exponentialRampToValueAtTime(.00001,st+decay);
   o.connect(a);a.connect(output);o.start(st);o.stop(st+decay+.032);
 }
}
function ping(n){
 if(!enabled)return;
 const now=ac.currentTime;
 for(let i=0;i<2;i++){
  const o=ac.createOscillator(),a=ac.createGain(),start=now+.23*i;
  o.frequency.setValueAtTime([293,220,147,73][n]*(i?1.5:1),start);
  a.gain.setValueAtTime(.0001,start);a.gain.exponentialRampToValueAtTime(.061,start+.09);a.gain.exponentialRampToValueAtTime(.0001,start+2.5);
  o.connect(a);a.connect(toneBus);o.start(start);o.stop(start+2.6)
 }
}
function refreshNotes(){
 byId('count').textContent=heldNotes.length?'已经留下 '+heldNotes.length+' 个音符':'还没有留下音符';
 byId('clear').disabled=!heldNotes.length;
 byId('reply').innerHTML=heldNotes.length?'你随手弹过的旋律，<br>有一头鲸记住了。':'你还没开口，<br>鲸先唱了起来。';
}
function remember(x,y){
 const n=clamp(Math.floor(x*12),0,11);
 tone(n);
 if(atEnd())return;
 const now=performance.now(),prev=heldNotes.at(-1);
 const delay=prev?clamp(now-prev.time,157,970):0;
 heldNotes.push({n,x,y,delay,time:now});
 if(heldNotes.length>12)heldNotes.shift();
 refreshNotes();
}
function endCall(){
 for(const timer of replay)clearTimeout(timer);
 replay=[];replaying=false;
 if(callSource){try{callSource.stop()}catch{}callSource=null}
 if(scoreBus)scoreBus.gain.setTargetAtTime(.68,ac.currentTime,.65);
 repeat.querySelector('span')?.remove();
 repeat.innerHTML='<svg><use href="#again"/></svg>重听回声';
}
function later(fn,delay){replay.push(setTimeout(fn,delay))}
function answer(){
 endCall();
 const song=heldNotes.length?heldNotes.slice():[5,7,9,8,6,4,5].map((n,i)=>({n,delay:[0,650,310,690,830,530,780][i]}));
 if(enabled&&scoreBus)scoreBus.gain.setTargetAtTime(.33,ac.currentTime,.6);
 replaying=true;repeat.innerHTML='<svg><use href="#pause"/></svg>停止回声';
 later(()=>{
  if(!enabled||!whaleBuffer)return;
  callSource=ac.createBufferSource();callSource.buffer=whaleBuffer;
  const g=ac.createGain();g.gain.value=.74;callSource.connect(g);g.connect(master);callSource.start()
 },300);
 let ms=1260;
 song.forEach(({n,delay},i)=>{
  if(i)ms+=delay;
  later(()=>{
   tone(n,1,true);
   const x=(.12+(n+.5)/12*.76)*W,y=(portrait?.31:.46)*H+H*.08*Math.sin(i*.95);
   pulseAt(x,y,true,true,n)
  },ms);
 });
 later(endCall,Math.max(12800,ms+1800));
}
repeat.onclick=()=>{
 if(!enabled){userMuted=false;audioChange(true);answer();return}
 if(replaying)endCall();else answer()
};
byId('clear').onclick=()=>{heldNotes=[];endCall();refreshNotes();message('已清空旋律')};
refreshNotes();
