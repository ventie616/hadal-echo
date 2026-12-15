'use strict';
const water=all('.water'),surface=byId('sea'),life=byId('life'),upper=surface.getContext('2d'),lower=life.getContext('2d');
const films=all('.media video'),motion=films.map(v=>v.parentNode);
let W,H,ratio,portrait,swirl=0,drift=0,fish=[],dust=[],waves=[],bubbles=[],motes=[],flares=[],trails=[];
let aimX=0,aimY=0,px=0,py=0;
const swarm=new Image(),rays=new Image();swarm.src='swarm.webp';rays.src='fins.webp';
let seed=27263;
const rnd=()=>{seed=(Math.imul(seed,1664525)+1013904223)>>>0;return seed/4294967296};
const gauss=()=>rnd()+rnd()+rnd()-1.5;
function fit(){
 W=surface.clientWidth;H=surface.clientHeight;ratio=Math.min(devicePixelRatio||1,1.65,1610/Math.max(W,H));
 portrait=matchMedia('(max-aspect-ratio:12/10) and (min-height:520px)').matches;
 for(const s of [surface,life]){s.width=W*ratio;s.height=H*ratio;s.getContext('2d').setTransform(ratio,0,0,ratio,0,0)}
 seed=21224;
 dust=Array.from({length:Math.min(1400,Math.floor(W*H/980)+242)},()=>({x:rnd(),y:rnd(),z:rnd()**3,r:rnd(),a:rnd()*TAU}));
 fish=Array.from({length:portrait?300:520},()=>({x:rnd(),y:gauss(),z:rnd(),a:rnd()*TAU,v:rnd()}));
 bubbles=Array.from({length:62},()=>({x:rnd(),y:rnd(),a:rnd()*TAU,z:rnd()}));
}
fit();addEventListener('resize',fit);
function sprite(color){
 const can=document.createElement('canvas');can.width=can.height=96;
 let g=can.getContext('2d'),gl=g.createRadialGradient(48,48,0,48,48,48);
 for(let [r,a] of [[0,'ff'],[.048,'ed'],[.12,'82'],[.25,'34'],[.5,'10'],[1,'00']])gl.addColorStop(r,color+a);
 g.fillStyle=gl;g.fillRect(0,0,96,96);return can
}
const glows=['#99eeff','#65f5f4','#ff8fd3','#ffd589','#fffffc','#9c95ff'].map(sprite);
function shine(ctx,x,y,r,idx,a){
 ctx.globalAlpha=clamp(a);ctx.drawImage(glows[idx],x-r,y-r,r*2,r*2)
}
function openFilm(i){
 const v=films[i];
 if(!v.getAttribute('src')){v.src=v.dataset.file+'.mp4';v.muted=true}
 if(v.paused&&!v.error&&!document.hidden){v.play().catch(()=>{})}
}
function updateFilm(v,o){
 if(o>.004&&!reduced){if(v.paused&&!v.dataset.blocked&&!document.hidden){v.dataset.blocked='1';openFilm(films.indexOf(v));}}
 else if(v.dataset.blocked){v.pause();delete v.dataset.blocked}
}
function layer(el,alpha,dy,size,dx=0){
 el.style.opacity=alpha;
 if(alpha>0)el.style.transform='translate3d(calc(-50% + '+dx+'px),calc(-50% + '+dy+'px),0) scale('+size+')';
}
function pulseAt(x,y,big,reply=false,n=0){
 const group=reply?3:Math.round(pos),R=Math.min(W,H);
 const count=big?65:12;
 waves.push({x,y,t:0,max:R*(big?.255:.118),c:group,big,reply,n});
 if(waves.length>26)waves.shift();
 for(let i=0;i<count;i++){
  let theta=rnd()*TAU;
  motes.push({x,y,a:theta,z:.22+rnd(),r:R*(big?.157:.066)*(.48+.62*rnd()),life:.69+rnd()*1.58,t:0,c:rnd()<.66?group:4})
 }
 if(motes.length>600)motes.splice(0,motes.length-600);
}
function zap(dt){
 upper.save();upper.globalCompositeOperation='lighter';
 for(const o of waves){
  o.t+=dt;let f=Math.min(o.t/2.35,1),d=o.max*(1-Math.exp(-3.4*f));
  let fade=(1-f)**2;
  upper.lineWidth=.86;upper.strokeStyle=['#b5eaff','#99ffff','#ffbae2','#ffe4ab'][o.c];
  for(let l=0;l<3;l++){
   let j=d*(1-l*.119);
   upper.beginPath();upper.arc(o.x,o.y,j,0,TAU);upper.globalAlpha=fade*(.65-l*.24);upper.stroke()
  }
  shine(upper,o.x,o.y,o.max*(.12+f*.9),o.c,fade*.85);
  if(o.reply)shine(upper,o.x,o.y,d*1.6,3,fade*.41)
 }
 for(let m of motes){
  m.t+=dt;let u=m.t/m.life,k=(1-Math.exp(-4*u))*m.r,a=m.a+u*.71,xx=m.x+Math.cos(a)*k,yy=m.y+Math.sin(a)*k-47*u*u;
  shine(upper,xx,yy,m.z*9,m.c,(1-u)*m.z*.91)
 }
 waves=waves.filter(w=>w.t<2.35);motes=motes.filter(m=>m.t<m.life);
 upper.restore()
}
function flecks(t,pos){
 let ctx=upper;ctx.save();ctx.globalCompositeOperation='lighter';
 const color=pos>2.65?'#ffdfbe':pos>1.5?'#e5ceff':'#d1efff';
 ctx.fillStyle=color;
 let R=Math.min(W,H);
 for(const s of dust){
  let z=.09+s.z*.9;
  let x=((s.x+Math.sin(t*.18+s.a)*.039+z*px*.046+2)%1)*W;
  let y=((s.y+6-drift*(.028+.059*z)-pos*(.45+z*.85)+py*.036*z)%1+1)%1*H;
  let a=(.25+.7*(.5+.5*Math.sin(t*.92+s.a)))*(.23+.7*s.r);
  let size=(.46+1.84*z*s.r)*clamp(R/600,.72,1.6);
  if(pos>1.39)size*=1.24;
  if(s.z>.72||s.r>.914||pos>1.55&&s.r>.85){
   let c=pos>2.7?s.r>.44?3:0:pos>1.5?s.z>.43?2:5:s.r>.945?4:0;
   shine(ctx,x,y,size*(s.z>.98?14:5.7),c,a*(s.z>.98?.37:.92));
  }else{ctx.globalAlpha=a*.8;ctx.fillRect(x,y,size,size)}
  if(s.z>.775&&Math.abs(swirl)>.04){
   ctx.globalAlpha=a*.25;ctx.fillRect(x,y,.85,-s.z*clamp(swirl,-1,1)*37)
  }
 }
 ctx.restore()
}
function shaft(t,alpha){
 if(alpha<=.002)return;
 let g=lower;g.save();g.globalCompositeOperation='screen';
 let x=(portrait?.54:.615)*W;
 const grad=g.createLinearGradient(0,0,0,H*.72);grad.addColorStop(0,'#95eaffb3');grad.addColorStop(1,'#4cbeff00');
 g.fillStyle=grad;
 for(let i=0;i<38;i++){
  let a=i*17.516,tan=.72*Math.sin(a)+.03*Math.sin(.38*t+a),b=x+tan*H*.18;
  g.globalAlpha=alpha*(.011+.026*(1+Math.sin(t*.6+a)));
  g.beginPath();g.moveTo(b,0);g.lineTo(b+H*.73*tan,H*.78);g.lineTo(b+H*(.73*tan+.023),H*.78);g.lineTo(b+8,0);g.fill()
 }
 g.restore()
}
function distant(t,q){
 if(!swarm.naturalWidth)return;
 let g=lower;g.save();g.globalCompositeOperation='screen';
 const school=portrait?[[.113,.32,.25,-.64,.46],[.755,.461,.17,-.81,.35],[.882,.20,.142,.16,.34],[.27,.158,.111,-.81,.43]]:[[.37,.267,.135,-.68,.42],[.412,.682,.195,-.87,.6],[.312,.77,.095,-.7,.44],[.896,.637,.181,-.16,.48],[.878,.24,.092,-.73,.39],[.206,.17,.068,-.98,.24]];
 for(const [nx,ny,a,b,o]of school){
  let sz=Math.min(W,H*1.4)*a;
  let x=nx*W+17*Math.sin(t*.21+ny*32)+px*17,y=ny*H+H*.018*Math.cos(t*.37+nx*26)-q*H*(.48+a)+py*13;
  g.save();g.translate(x,y);g.rotate(b+.072*Math.sin(t*.37+a*23));g.globalAlpha=o*(1-smooth((q-.1)/.48));let f=Math.floor((t*6+nx*112)%54);g.drawImage(swarm,f%9*176,Math.floor(f/9)*220,176,220,-sz*.58,-sz*.418,sz,sz*1.25);g.restore();
 }
 g.restore()
}
function shoal(t,p,alpha){
 if(alpha<.01)return;
 const g=upper;g.save();
 const strong=p>.48;
 const n=strong?fish.length:Math.round(fish.length*.29);
 for(let i=0;i<n;i++){
  const s=fish[i],z=s.z,amp=.44+.56*z;
  const u=(s.x*1.14+.018*t*(.97+.045*s.v))%1.14-.07;
  const k=strong?u*6+t*.23:u*4-.4*t;
  const fy=strong?.493+.16*Math.sin(k)+.071*Math.cos(k*2):.73+.073*Math.sin(k);
  const width=strong?.065+.074*Math.cos(k*.85)**2:.059;
  let x=(strong?1-u:u)*W+px*14*z, y=(fy+s.y*width+.009*Math.sin(t*1.8+s.a)+.023*(1-z)-(strong?p-1:p)*.68)*H;
  let th=(strong?-.4*Math.cos(k):.21*Math.cos(k))+.07*Math.sin(t*.92+s.a);
  const length=(strong?12:8)*amp*clamp(Math.min(W,H)/640,.77,1.6)*(1+.36*Math.sin(s.a*4));
  const gX=(strong?-1:1)*length,gY=length;
  const fl=.104*Math.sin(t*8+s.a);
  g.setTransform(gX*ratio,gY*th*ratio,-th*gX*ratio,gY*ratio,x*ratio,y*ratio);
  g.globalAlpha=alpha*(.38+.58*z);g.fillStyle=strong?'#00121d':'#00111f';
  g.beginPath();g.moveTo(.52,0);g.quadraticCurveTo(.26,-.24,-.32,-.035);g.lineTo(-.56+fl,-.18);g.lineTo(-.5+fl,0);g.lineTo(-.56+fl,.16);g.lineTo(-.32,.027);g.quadraticCurveTo(.22,.19,.52,0);g.fill();
  g.globalAlpha*=.14+.81*Math.pow(.5+.5*Math.sin(s.a*17+t*3+u*11),6);
  g.fillStyle='#7be5ff';g.fillRect(-.097,-.077,.38,.055)
 }
 g.restore()
}
// Pre-rendered mesh cycle. Each ray has its own phase and course.
function ray(t,nx,ny,scale,phase,opacity,bank){
 if(!rays.naturalWidth)return;
 const g=upper,w=scale*Math.min(W,H*1.55);
 const frame=Math.floor((t*12+phase*8)%48);
 g.save();g.translate(nx*W,ny*H);
 g.rotate(bank-.28+.055*Math.cos(t*.58+phase));
 g.globalAlpha=opacity;
 g.drawImage(rays,(frame%8)*496,Math.floor(frame/8)*496,496,496,-.483*w,-.46*w,w,w);
 g.restore()
}
function lifeAt(t,p){
 lower.clearRect(0,0,W,H);
 if(p<.76){
  shaft(t,1-smooth(p*2));distant(t,p)
 }
 if(p<1.76)shoal(t,p,1-smooth((p-1.17)/.56));
 const k=smooth((p-.18)/.63)*(1-smooth((p-1.24)/.54));
 if(k>0){
  let dx=.083*Math.cos(t*.23)+px*.033,dy=(1-p)*.68+py*.021+.022*Math.sin(.82*t);
  const mid=portrait?.291:.319;
  ray(t,.364+dx*.42,mid-.146+dy,.164,2.3,k*.58,.35);
  ray(t,.457+dx*.57,mid-.077+dy,.196,1.54,k*.78,.26);
  ray(t,.745+dx*.83,mid-.141+dy,.126,.17,k*.48,.46);
  ray(t,(portrait?.52:.629)+dx*.89,mid+.074+dy,portrait?.67:.475,0,k,.25);
 }
 if(p>1.35&&p<2.62){
  const a=smooth((p-1.35)/.48)*(1-smooth((p-2.1)/.52));
  lower.save();lower.globalCompositeOperation='lighter';
  for(let i=0;i<68;i++){
   const s=fish[i];
   shine(lower,((s.x+.023*Math.cos(i+t*.07))*W),(1.25-((s.z+.01*t)%1.3)+(2-p)*.75)*H,(.02+.143*s.v**3)*Math.min(W,H),i%2?2:5,(.15+.52*Math.sin(t*.62+i)**2)*a)
  }
  lower.restore()
 }
}
function depths(t,p){
 let f1=smooth((p-.17)/.61),f2=smooth((p-1.23)/.59),f3=smooth((p-2.22)/.69);
 water.forEach((el,i)=>{
  const f=[1-f1,f1*(1-f2),f2*(1-f3),f3][i];
  if(f>0)el.style.transform='translate3d('+((px*.009)*W)+'px,'+((i-p)*H*.191+py*H*.009)+'px,0) scale('+(1+.42*Math.abs(i-p))+')';
  el.style.opacity=f===0?0:Math.min(1,1.18*f)
 });
 const jelly=1-smooth((p-.09)/.58),flower=smooth((p-1.29)/.46)*(1-smooth((p-2.1)/.6)),whale=smooth((p-2.48)/.49);
 layer(motion[2],jelly,-p*H*.85+py*15+.022*H*Math.sin(t*.25),1+.27*p,px*21+.016*W*Math.sin(t*.17));
 layer(motion[0],flower,(2-p)*H*.76+py*12,1+(p-2)*.4,px*18);
 layer(motion[1],whale,(3-p)*H*.54+py*12,1-(3-p)*.48,px*15+.027*W*Math.cos(t*.14));
 [flower,whale,jelly].forEach((o,i)=>updateFilm(films[i],o));
 if(!reduced){
  if(p>.47&&p<1.5)films[0].preload='auto';
  if(p>1.72&&p<2.63)films[1].preload='auto';
  for(const v of films)if(v.preload==='auto'&&!v.getAttribute('src'))v.src=v.dataset.file+'.mp4';
 }
}
function paint(t,dt,p){
 const now=reduced?0:t;
 px+=(aimX-px)*Math.min(dt*2.6,1);py+=(aimY-py)*Math.min(dt*2.6,1);
 if(!reduced)drift+=dt*.37;
 depths(now,p);upper.clearRect(0,0,W,H);lifeAt(now,p);flecks(now,p);zap(dt);
}
