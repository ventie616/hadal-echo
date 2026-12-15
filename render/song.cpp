#include "light.h"
const V gold{1,.43,.134},ice{.14,.58,1.05},star{1,.84,.56},rust{1,.21,.036};
float radius(float u,bool w){
 static float profile[][2]={{0,0},{.078,.09},{.101,.102},{.114,.125},{.128,.138},{.134,.147},{.149,.154},{.16,.152},{.158,.147},{.152,.133},{.142,.117},{.128,.096},{.116,.081},{.093,.065},{.075,.052},{.056,.042},{.045,.034},{.032,.025},{.028,.023},{.028,.034},{.006,.03}};
 float x=powf(u,.855f)*20;
 int i=min((int)x,19);x-=i;
 float a=profile[max(0,i-1)][w],b=profile[i][w],c=profile[i+1][w],d=profile[min(20,i+2)][w];
 return .5f*((2*b)+(-a+c)*x+(2*a-5*b+4*c-d)*x*x+(-a+3*b-3*c+d)*x*x*x);
}
vector<unsigned char> draw(int W,float time){
 int H=W*9/16;
 Image img(W,H);float s=W*.493f;RNG r{9430};float t=time*T;
 float yaw=.48f+.134f*sin(t),roll=.33f+.094f*sin(t-.52f),pitch=.247f+.082f*cos(t);
 auto cam=[&](V p){return p.rx(roll).ry(yaw).rz(pitch);};
 auto point=[&](V p,V color,float light,float drift=0){
  V m=cam(p);
  float k=s/(1-.32f*m.z);
  float x=W*.51f+k*m.x,y=H*.43f+k*m.y+H*.041f*sin(t);
  float scatter=.5f+.5f*sin(p.x*9-p.y*7+t*2);
  x+=k*drift*(.12f+.35f*scatter);y+=k*drift*(.13f*sin(p.z*22+2*t)+.15f*cos(12*p.x-3*t));
  img.add(x,y,color*(light*sq(W/1280.f)*(.91f+.25f*m.z)));
 };
 auto spine=[&](float u){
  return V{-.745f+1.51f*u,.019f-.017f*sq(sin(PI*u))+.021f*cos(PI*u)-u*sq(u)*(.19f+.194f*sin(t*2-u*5.2f)),.045f*sin(2*PI*u+t)*u};
 };
 auto surface=[&](float u,float a){
  float rr=radius(u,0),rw=radius(u,1);
  float dy=sin(a);
  float top=rr;
  if(dy<0)top*=.57f+.46f*sm(u*4.1f);
  float fins=expf(-sq((u-.669f)/.054f))*powf(max(0.f,-dy),18)*.048f;
  V ext=V{0,top*dy-fins,rw*cos(a)};
  return spine(u)+ext;
 };
 // Clouds of pinpoints and luminescent skin, lit from above.
 for(int i=0;i<552000;i++){
  float u=r(),a=T*r(),dy=sin(a),dz=cos(a);
  float rr=radius(u,0);
  V p=surface(u,a);
  float facing=cam({-.26f+u*.84f,dy,dz}).z;
  float edge=powf(sat(1-abs(facing)),5);
  float speck=powf(r(),11);
  float flash=sq(sat(.5f+.5f*cos(25*u+a*2+t*3)));
  float energy=(.019f+.082f*edge+.82f*speck)*(.5f+flash*.46f+edge*1.65f)
               *(.42f+rr*4.4f)*(.52f+.52f*sm(facing*9)+.49f*sat(-dy));
  float drift=r();drift=powf(drift,19);
  p.y+=r.g()*(.001f+.074f*drift);p.z+=r.g()*(.001f+.04f*drift);
  V color=mix(gold,ice,.82f*sat(.46f*sin(a*4+16*u+t)+dy*.56f+.24f));
  point(p,color,energy*(1-.17f*drift),drift);
 }
 // Light follows the curvature along the flanks.
 for(int k=0;k<125;k++){
  float a=k*T/125,v=r(),start=r()*.35f;
  for(int i=0;i<840;i++){
   float u=start+.65f*i/840.f;
   V p=surface(u,a+.12f*sin(u*7+.32f*sin(t))*sm(u*5));
   float focus=sq(sat(.5f+.5f*sin(u*23+k*1.78f-t*3)));
   point(p,gold,focus*(.02f+.08f*v));
  }
 }
 // Grooves under the throat.
 for(int k=0;k<27;k++){
  float a=k*.053f+.092f;
  for(int j=0;j<560;j++){
   float v=j/560.f,u=.011f+.46f*v;
   float angle=a+.45f*sm(v);
   point(surface(u,angle),mix(star,ice,.45f),(.045f+.19f*sq(cos(k)))*sat((.76f-v)*4));
  }
 }
 // Jaw, rostral tubercles, eye and dorsal fin.
 for(int j=0;j<920;j++){
  float u=.002f+.29f*j/920.f;
  float a=.06f-.14f*sin(PI*u/.29f)+.064f*cos(PI*u/.29f);
  V p=surface(u,a);
  point(p,star,.65f);
  if(j%38==0)for(int i=0;i<65;i++)point(p+V{.003f*r.g(),.002f*r.g(),.003f*r.g()},gold,.16f);
  float v=.58f+.155f*j/920.f;
  V base=surface(v,-1.57f);
  for(int i=0;i<20;i++){
   float f=r()*sm((v-.59f)/.085f)*sm((.73f-v)/.062f);
   V d={.044f*f,-.043f*f,.004f*r.g()};point(base+d,gold,.056f);
  }
 }
 V eye=surface(.262f,-.025f);for(int i=0;i<880;i++){
  float a=T*r();point(eye+V{.007f*cos(a),.004f*sin(a),.0001f},star,.29f);
 }
 point(eye,star,49);
 // Long pectoral flippers.
 for(int side:{-1,1})for(int i=0;i<119000;i++){
  float u=r(),v=2*r()-1;
  float rr=.046f*(.57f+.52f*sin(3.5f*u))*powf(1-u,.46f)+.008f*(1-u);
  rr*=1+.053f*sin(21*PI*u);
  V p=surface(.327f,side==1?.32f:PI-.32f);
  float a=-.063f+side*.22f*sin(t+.29f);
  p+=V{u*(.27f+.086f*u)+rr*v,.17f*u+.062f*sin(PI*u)+.05f*u*sin(t+.12f)-rr*v*.81f,side*.32f*u-.029f*sin(u*3)*side+rr*v*.74f}.rx(a*side);
  float light=.039f+.16f*powf(abs(v),10)+.46f*powf(r(),11);
  point(p,mix(star,ice,.14f+.54f*u),light*(side==1?.87f:.23f)*(.5f+.5f*sq(cos(u*9-t*2))));
 }
 // Swept tail lobes bend along the peduncle.
 for(int i=0;i<114000;i++){
  float u=r()*2-1,a=abs(u),v=r();
  float len=(.088f+.036f*sin(PI*a))*(1-a*a);
  V p=spine(.928f);
  float dx=.154f*powf(a,1.51f)+(.033f*exp(-a*24.f))+len*v;
  V d={dx,.015f*sin(2.8f*a)+.026f*sin(v*PI)*(1-a),u*.262f};
  p+=d.rz(-.34f-.42f*cos(t*2-5.25f)).rx(-1.02f+.18f*sin(t));
  float power=.074f+.20f*powf(abs(2*v-1),7)+.38f*powf(r(),12);
  point(p,mix(gold,star,.5f*a),power);
 }
 // Trailing dust in the wake.
 for(int i=0;i<47000;i++){
  float f=r(),a=T*r();
  float u=.6f+.4f*r(),d=f*f;
  V p=surface(u,a);
  p+=V{d*.48f,r.g()*(.025f+.13f*d)+d*.103f*sin(5.25f*u+2*t),.1f*r.g()};
  point(p,mix(ice,star,r()),powf(r(),7)*1.45f*(1-d),d);
 }
 return img.finish(2.1,.185f,16);
}
int main(int argc,char**argv){
 int w=atoi(argv[1]),n=atoi(argv[2]);float t=argc>3?atof(argv[3]):0;
 #pragma omp parallel for ordered schedule(dynamic)
 for(int i=0;i<n;i++){
  auto a=draw(w,t+i/(float)n);
  #pragma omp ordered
  fwrite(a.data(),1,a.size(),stdout);
 }
}
