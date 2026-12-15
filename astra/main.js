'use strict';
const $=s=>document.querySelector(s), all=s=>[...document.querySelectorAll(s)], id=n=>document.getElementById(n);
const icon=(button,name)=>button.querySelector('use').setAttribute('href','#'+name);
const reduce=matchMedia('(prefers-reduced-motion: reduce)').matches;
const head=$('header'), lab=id('story'), hero=id('top'), clip=id('strike'), video=id('film'), filmBox=id('movie'), light=id('sun'), ambience=id('ambience');
let moving=!reduce,music=false,inView=true,imm=false,noticeTimer;
function toast(text){
 id('notice').textContent=text;id('notice').classList.add('live');
 clearTimeout(noticeTimer);noticeTimer=setTimeout(()=>id('notice').classList.remove('live'),2350);
}
function menu(b){
 head.classList.toggle('open',b);id('menuKey').setAttribute('aria-expanded',b);icon(id('menuKey'),b?'close':'menu');
}
id('menuKey').onclick=()=>menu(!head.classList.contains('open'));
document.addEventListener('click',e=>{if(!e.target.closest('#menuKey'))menu(false)});
const anchors=all('nav a'), sections=all('main>section');
function scrollCheck(){
 head.classList.toggle('stuck',scrollY>32);
 let i=sections.findLastIndex(el=>el.getBoundingClientRect().top<=Math.max(95,innerHeight*.32));
 if(scrollY+innerHeight>=document.documentElement.scrollHeight-8)i=3;
 anchors.forEach((a,j)=>{a.classList.toggle('active',j===i);if(j===i)a.setAttribute('aria-current','location');else a.removeAttribute('aria-current')});
}
addEventListener('scroll',scrollCheck,{passive:true});scrollCheck();
function resize(c){
 const d=Math.min(2,devicePixelRatio||1),w=c.clientWidth,h=c.clientHeight;
 if(!w||!h)return;
 c.width=w*d;c.height=h*d;const ctx=c.getContext('2d');ctx.setTransform(d,0,0,d,0,0);
 return [ctx,w,h];
}
function observe(e,fn){new ResizeObserver(fn).observe(e)}
// Two star layers. The terrain and the stellar vortex are rendered separately.
let stars=[],sky,epoch=0,prev=0,sparkID=0;
function heavens(){
 sky=resize(id('sky'));if(!sky)return;
 const [ctx,w,h]=sky;
 let state=716,rand=()=>((state=Math.imul(48271,state)>>>0)/4294967296);
 stars=Array.from({length:Math.max(420,w*h/820)},()=>[rand()*w,rand()*h,.25+rand()**4*.87,rand()*6.28,rand()**3*.79+.16]);
 paint(0);
}
function paint(t){
 if(!sky)return;
 if(t){epoch+=Math.min(t-prev,100);prev=t}
 const [ctx,w,h]=sky;ctx.clearRect(0,0,w,h);
 ctx.fillStyle='#fff3e3';
 for(const [a,b,r,phi,l] of stars){
  let y=(b+h-epoch*r*.0019%h)%h;
  let x=a+Math.sin(epoch*.0002+phi)*3;
  ctx.globalAlpha=l*(.69+.3*Math.sin(epoch*.0012+phi));
  ctx.beginPath();ctx.arc(x,y,r,0,2*Math.PI);ctx.fill();
  if(r>.92&&l>.62){
   ctx.globalAlpha*=.4;ctx.fillRect(x-.34,y-4,.68,8);ctx.fillRect(x-4,y-.34,8,.68);
  }
 }
 ctx.globalAlpha=1;
 if(!reduce||moving){
  const k=(epoch%12500)/1500;if(k<1){
   const x=w*(.53+.23*k),y=h*(-.02+.32*k);
   const gr=ctx.createLinearGradient(x-.095*w,y-.132*h,x,y);
   gr.addColorStop(0,'#ffdcaa00');gr.addColorStop(1,'#fff7ddee');
   ctx.strokeStyle=gr;ctx.lineWidth=1;ctx.beginPath();ctx.moveTo(x-.095*w,y-.132*h);ctx.lineTo(x,y);ctx.stroke();
  }
 }
}
function twinkle(t){if(t-prev>40)paint(t);sparkID=requestAnimationFrame(twinkle)}
observe(id('sky'),heavens);
function updateMedia(){
 cancelAnimationFrame(sparkID);
 let go=moving&&inView&&!filmBox.open&&!document.hidden;
 if(go){
  if(!light.getAttribute('src'))light.src='light.mp4';
  light.muted=true;
  light.play().catch(()=>{if(!light.paused)return;$('.orb').classList.remove('moving')});
  sparkID=requestAnimationFrame(twinkle);
 }else light.pause();
 if(music&&!filmBox.open&&clip.paused&&!document.hidden){
  ambience.volume=.48;
  ambience.play().catch(e=>{if(e.name!=='AbortError'){toggleSound(false);toast('音乐暂时无法播放')}});
 }else ambience.pause();
}
light.onplaying=()=>$('.orb').classList.add('moving');
function toggleSound(v){
 music=v;id('sound').setAttribute('aria-pressed',v);id('soundText').textContent=v?'音乐 · 开':'音乐 · 关';updateMedia();
}
id('sound').onclick=()=>toggleSound(!music);
function motion(){
 let b=id('motion');icon(b,moving?'pause':'play');b.title=moving?'暂停动画':'播放动画';b.setAttribute('aria-label',b.title);updateMedia();
}
id('motion').onclick=()=>{moving=!moving;motion()};
motion();
new IntersectionObserver(([entry])=>{inView=entry.isIntersecting;updateMedia()}).observe(hero);
document.addEventListener('visibilitychange',()=>{if(document.hidden){clip.pause();video.pause()}updateMedia()});
function immersive(v){
 imm=v;document.body.classList.toggle('immersive',v);
 [head,$('.heroText'),$('.scroll'),...sections.slice(1),$('footer')].forEach(el=>el.inert=v);
 if(v){
  window.scrollTo({top:0,behavior:'instant'});
  chimeOn(music);
  toast(music?'触碰星空，弹奏光点':'触碰星空 · 左下角可开启星音');
 }else{clearHarp();id('notice').classList.remove('live')}
 let b=id('wide');b.setAttribute('aria-pressed',v);b.title=v?'退出沉浸模式':'沉浸模式';b.setAttribute('aria-label',b.title);icon(b,v?'close':'expand');
}
id('wide').onclick=()=>immersive(!imm);
document.addEventListener('keydown',e=>{if(e.key==='Escape'){if(imm)immersive(false);menu(false)}});
id('watch').onclick=()=>{
 menu(false);filmBox.showModal();clip.pause();updateMedia();
 video.currentTime=0;video.volume=.76;video.play().catch(()=>{});
};
id('cross').onclick=()=>filmBox.close();
filmBox.addEventListener('click',e=>{if(e.target===filmBox)filmBox.close()});
filmBox.addEventListener('close',()=>{video.pause();updateMedia()});
id('toLab').onclick=()=>{filmBox.close();activate(0);$('#tabs').scrollIntoView({block:'start'})};
// The demonstrations use the same times and sound effects as the edit.
const tabs=all('#tabs button');
let tab=0;
function activate(i){
 tab=i;clip.pause();
 tabs.forEach((b,n)=>{b.setAttribute('aria-selected',i===n);b.tabIndex=n===i?0:-1;id(b.getAttribute('aria-controls')).hidden=i!==n});
 if(i===1)math();
 if(i===2)drawField();
}
tabs.forEach((b,i)=>{
 b.tabIndex=i===0?0:-1;
 b.onclick=()=>activate(i);
 b.onkeydown=e=>{
  if(['ArrowLeft','ArrowRight','Home','End'].includes(e.key)){
   e.preventDefault();let n=e.key==='Home'?0:e.key==='End'?2:(i+(e.key==='ArrowLeft'?2:1))%3;
   activate(n);tabs[n].focus();
  }
 };
});
const seek=id('seek'),clipKey=id('clipKey');
let wave,peaks=[],raf;
fetch('peaks.json').then(r=>r.json()).then(a=>{peaks=a;paintWave()}).catch(()=>{});
function paintWave(){
 if(!wave)return;
 const [c,w,h]=wave;
 c.clearRect(0,0,w,h);
 let x=w*seek.value/8.8;
 for(let i=0;i<w;i+=3){
  let l=Math.max(.035,peaks[Math.round(8.8*i/w*400/12)]||0)*h*.87;
  c.fillStyle=i<=x?'#ffc592':'#827875';
  c.fillRect(i,(h-l)/2,2,l);
 }
 c.fillStyle='#ffbe85';for(let s of [5,7])c.fillRect(w*s/8.8,4,1,h-8);
 c.fillStyle='white';c.fillRect(Math.min(w-2,x),0,2,h);
}
function stamp(sec){seek.value=sec;id('stamp').textContent=(+seek.value).toFixed(2).padStart(5,'0')+' s';paintWave()}
function syncClip(){stamp(clip.currentTime);if(!clip.paused)raf=requestAnimationFrame(syncClip)}
function clipState(){let p=clip.paused;icon(clipKey,p?'play':'pause');clipKey.setAttribute('aria-label',p?'播放原声片段':'暂停原声片段');updateMedia();cancelAnimationFrame(raf);syncClip()}
observe(id('wave'),()=>{wave=resize(id('wave'));paintWave()});
clip.onplay=clip.onpause=clipState;
clip.onended=()=>stamp(8.8);
function playClip(){
 if(!clip.paused){clip.pause();return}
 if(clip.currentTime>=8.79)clip.currentTime=0;
 clip.volume=.76;clip.play().catch(()=>toast('请点击片段重试'));
}
clip.onclick=clipKey.onclick=playClip;
new IntersectionObserver(([e])=>{if(!e.isIntersecting)clip.pause()}).observe(clip);
let pendingSeek=null;
function goTime(v){
 clip.pause();
 if(clip.readyState<1){
  pendingSeek=Number(v);
  if(clip.preload!=='auto'){clip.preload='auto';clip.load()}
 }else clip.currentTime=Number(v);
 stamp(v)
}
clip.onloadedmetadata=()=>{if(pendingSeek!==null){clip.currentTime=pendingSeek;stamp(pendingSeek);pendingSeek=null}};
clip.onseeked=()=>{if(clip.paused&&!clip.seeking)stamp(clip.currentTime)};
seek.oninput=()=>goTime(seek.value);
all('[data-time]').forEach(b=>b.onclick=()=>goTime(b.dataset.time));
function math(){
 let seconds=+id('delay').value,speed=+id('speed').value,d=+(seconds*speed).toFixed(1);
 id('distance').innerHTML=d+' <small>米</small>';
 id('delta').textContent=seconds.toFixed(1)+' s';id('velocity').textContent=speed+' m/s';
 id('formula').textContent=speed+' × '+seconds.toFixed(1)+' = '+d+' m';
 const spec=resize(id('rangeArt'));if(!spec)return;
 const [c,w,h]=spec,y=h*.72,src=.08*w,end=w*(.08+.84*d/1850);
 c.save();c.translate(src,y);
 const r=end-src;
 for(let j=1;j<=13;j++){
  c.strokeStyle='rgba(255,184,110,'+(.028+j*.018)+')';
  c.beginPath();c.arc(0,0,r*j/13,-.44,.44);c.stroke();
 }
 c.fillStyle='#ffffff40';c.fillRect(0,0,w*.84,1);
 c.fillStyle='#ffd5a9';c.fillRect(0,0,r,1.6);
 for(let a of [0,r]){
  const halo=c.createRadialGradient(a,0,1,a,0,29);
  halo.addColorStop(0,'#ffb069ac');halo.addColorStop(1,'#ffb06900');c.fillStyle=halo;c.fillRect(a-30,-30,60,60);c.fillStyle='#fff4df';c.beginPath();c.arc(a,0,3.2,0,Math.PI*2);c.fill();
 }
 c.restore();
}
observe(id('rangeArt'),math);
id('speed').oninput=id('delay').oninput=math;
id('resetMath').onclick=()=>{id('delay').value=2;id('speed').value=343;math()};
// Independent orbit ribbons projected through a perspective camera.
let field,rot=.45,elev=.38,drag,clock=0,flowFrame=0,prior=0,fieldShown=false;
function drawField(){
 if(!field)return;
 const [c,w,h]=field;
 c.clearRect(0,0,w,h);c.save();c.globalCompositeOperation='lighter';c.translate(w/2,h/2);
 const twist=+id('twist').value*.014,r=Math.min(w,h)*.33,angle=rot+clock*.29;
 let sa=Math.sin(angle),ca=Math.cos(angle),sb=Math.sin(elev),cb=Math.cos(elev);
 for(let n=0;n<114;n++){
  const phase=n/114*6.283185, v=phase+.15*Math.sin(phase*3+clock*.4);
  c.beginPath();c.lineWidth=n%8===0?1.3:.7;
  c.strokeStyle=n%8===0?'#ffe8c466':'#ff9d5342';
  let point;
  for(let j=0;j<=190;j++){
   let u=j/190*Math.PI*2;
   let b=v+twist*(1.42*Math.cos(2*u+clock*.36)+.46*Math.sin(3*u+v));
   let radius=.97+.28*Math.cos(b),px=radius*Math.cos(u),py=radius*Math.sin(u),pz=.48*Math.sin(b)+twist*.23*Math.sin(3*u+clock*.28);
   let x=ca*px-sa*pz,z=sa*px+ca*pz,y=py*sb+z*cb;
   let k=r/(1-(py*cb-z*sb)*.19);
   c.lineTo(x*k,y*k);
   if(j===Math.floor((clock*12+n*131.4)%190))point=[x*k,y*k];
  }
  c.stroke();if(point){c.fillStyle='#ffe4b3';c.fillRect(...point,1.5,1.5)}
 }
 c.restore();
}
function animate(t){
 if(!fieldShown||reduce)return;
 if(t-prior>32){if(!drag)clock+=Math.min(t-prior,70)*.001;prior=t;drawField()}
 flowFrame=requestAnimationFrame(animate);
}
const fl=id('flow');
new IntersectionObserver(([e])=>{fieldShown=e.isIntersecting;cancelAnimationFrame(flowFrame);if(fieldShown)animate(performance.now())}).observe(fl);
observe(fl,()=>{field=resize(fl);drawField()});
fl.onpointerdown=e=>{fl.setPointerCapture(e.pointerId);drag=e};
fl.onlostpointercapture=()=>drag=null;
fl.onpointermove=e=>{if(drag){rot+=(e.clientX-drag.clientX)*.012;elev+=(e.clientY-drag.clientY)*.012;drag=e;drawField()}};
id('twist').oninput=drawField;
id('resetFlow').onclick=()=>{rot=.45;elev=.38;clock=0;id('twist').value=53;drawField()};
const prompts=[
 '请分析我上传的视频，分别标出闪光突变和第一声明显轰鸣的起始时间，给出两者的时间差。请列出你复查的帧和音频依据，把背景音乐、直达声和回声分开。如果素材不足，请说明时间误差，不要猜测。',
 '镜头拍到一道闪光，2.0 秒后录到轰鸣。若声速为 343 m/s，声源距离大约多少？列出成立条件与公式。把时差误差设为 ±0.1 秒，算出距离范围，并解释剪辑、气温和反射声会怎样改变结论。',
 '用一个可独立运行的 HTML 文件做三维光丝装置。让金色粒子沿空间曲线缓慢流动，用透视投影和叠加混合呈现层次。支持触摸旋转、暂停、调整缠绕度和复位。完成后在桌面和手机比例下各检查一帧，并验证交互。',
 '做一部 30 秒、24 fps 的原创天文概念片。先交远景、微距、结尾三帧分镜。黑色山谷里一点光掠过，5 秒处山谷亮起，7 秒处才听见低沉的轰鸣。让声波逐渐变成金色光丝，用一个缓慢拉远的镜头揭示其全貌。用代码渲染，配原创音乐，交付带声音的 MP4。请检查首尾画面和声画时间点。'
];
all('.copyPrompt').forEach(b=>{b.onclick=async()=>{
 const msg=prompts[b.dataset.for];
 try{await navigator.clipboard.writeText(msg);icon(b,'check');setTimeout(()=>icon(b,'copy'),1800);toast('提示词已复制')}
 catch{let box=id('textDialog');box.showModal();$('textarea').value=msg;$('textarea').select()}
}});
// The star harp only sounds after its own explicit toggle or when music is on.
const harp=id('harp'),chime=id('chime');
let harpSpec,audio,chiming=false,trails=[],harpRAF,lastChord=0,hand;
observe(harp,()=>{harpSpec=resize(harp)});
function chimeOn(b){
 chiming=b;chime.setAttribute('aria-pressed',b);
 chime.title=b?'关闭星音':'开启星音';chime.setAttribute('aria-label',chime.title);
 if(b){
  try{audio??=new AudioContext();audio.resume()}catch{chiming=false;chime.setAttribute('aria-pressed',false);toast('浏览器暂不支持星音')}
 }
}
function note(x,y){
 if(!chiming||!audio)return;
 const at=audio.currentTime;
 let notes=[50,53,55,57,60,62,65,67,69,72,74,77,79];
 const m=notes[Math.min(notes.length-1,Math.floor(Math.max(0,x)*notes.length))]+(y<.33?12:0);
 const freq=440*2**((m-69)/12);
 for(const [part,vol,release,late] of [[1,.098,2.8,0],[2.005,.03,1.5,0],[3.003,.008,.57,0],[1,.019,2.6,.36],[1.501,.014,1.9,.72]]){
  const start=at+late,o=audio.createOscillator(),g=audio.createGain();
  o.frequency.value=part*freq;g.gain.setValueAtTime(.00001,start);
  g.gain.exponentialRampToValueAtTime(vol,start+.013);g.gain.exponentialRampToValueAtTime(.00001,start+release);
  o.connect(g);g.connect(audio.destination);o.start(start);o.stop(start+release+.03);
 }
}
chime.onclick=()=>{chimeOn(!chiming);if(chiming){note(.55,.4);toast('星音已开启 · 试着划过天空')}else{toast('星音已关闭')}};
function clearHarp(){
 cancelAnimationFrame(harpRAF);trails=[];hand=null;harpRAF=null;
 if(harpSpec)harpSpec[0].clearRect(0,0,harpSpec[1],harpSpec[2]);
}
function ripple(t){
 if(!harpSpec||!imm)return clearHarp();
 let [c,w,h]=harpSpec;c.clearRect(0,0,w,h);c.globalCompositeOperation='lighter';
 trails=trails.filter(a=>t-a.t<2150);
 for(let a of trails){
  const age=Math.max(0,(t-a.t)/2150),fade=(1-age)**2;
  let r=a.r*(1-Math.exp(-age*4))+.2;
  const grad=c.createRadialGradient(a.x,a.y,0,a.x,a.y,r);
  grad.addColorStop(0,'#fff4c6');grad.addColorStop(.09,'#ffc472a3');grad.addColorStop(.57,'#eb611214');grad.addColorStop(1,'#ff730000');
  c.fillStyle=grad;c.globalAlpha=fade*.84;c.fillRect(a.x-r,a.y-r,2*r,2*r);
  c.strokeStyle='#ffd495';c.globalAlpha=fade*.44;c.lineWidth=.8;
  c.beginPath();c.arc(a.x,a.y,r*.85,0,Math.PI*2);c.stroke();
  c.fillStyle='#ffdeb4';
  for(let i=0;i<a.n;i++){
   let f=(i*1.618)%1,b=i*2.4+age*(2+f*4),d=r*(.39+.52*f+.17*Math.sin(b*3.1+age*6));
   let x=a.x+Math.cos(b)*d,y=a.y+Math.sin(b)*d+age*age*34;
   c.globalAlpha=fade*(.55+.45*Math.sin(i+age*29));c.fillRect(x,y,1.5+f,1.5+f);
  }
 }
 c.globalAlpha=1;
 harpRAF=trails.length?requestAnimationFrame(ripple):null;
}
function sendSpark(e,first){
 if(!harpSpec)return;
 let [,w,h]=harpSpec,x=e.offsetX,y=e.offsetY,t=performance.now();
 if(!first&&Math.hypot(x-hand.x,y-hand.y)<18)return;
 hand={x,y};
 trails.push({x,y,t,n:first?210:43,r:reduce?18:Math.min(w,h)*(first?.28:.114)});
 if(trails.length>35)trails.shift();
 if(!harpRAF)harpRAF=requestAnimationFrame(ripple);
 if(first||t-lastChord>155){note(x/w,y/h);lastChord=t}
}
harp.onpointerdown=e=>{harp.setPointerCapture(e.pointerId);sendSpark(e,true)};
harp.onpointermove=e=>{if(hand)sendSpark(e,false)};
harp.onlostpointercapture=()=>hand=null;
