#include "light.h"
const V blue{.034,.37,1},ice{.26,.90,1.29},ember{1,.29,.09},mauve{.65,.21,1.0},white{.79,1,1};
vector<unsigned char> draw(int w,int h,float t){
 Image img(w,h);RNG r{79437};
 float phase=t*T,cycle=phase*3;
 float pulse=.5f+.5f*sinf(cycle-.52f*cosf(cycle));
 float breath=.058f*sinf(cycle-.95f);
 float axis=.44f+.065f*cosf(phase);
 float angle=-.31f+.13f*sinf(phase);
 float scale=w*.5f,amp=sq(w/1024.f);
 auto put=[&](V p,V color,float v){
  p=p.rx(angle).rz(axis);
  float k=scale/(1-.15f*p.z);
  float x=w*.597f+p.x*k+.021f*w*sinf(phase),y=h*.346f+p.y*k+breath*scale;
  img.add(x,y,color*(amp*v*(1+.41f*p.z)));
 };
 float rad=.51f+.105f*pulse, ht=.443f-.088f*pulse;
 // A translucent bell and scalloped margin.
 for(int i=0;i<1980;i++){
  float a=i*T/1980,ca=cos(a),sa=sin(a);
  float u=a*16+.37f*sin(3*a)+.18f*cos(6*a+phase);
  float edge=.5f+.5f*cos(u),flute=.5f+.5f*cos(2*u+.3f);
  float seam=powf(edge,24),seam2=powf(flute,14);
  float spec=sq(sat(.41f-.58f*ca+.31f*sa));
  float focal=1+.7f*spec;
  for(int j=0;j<368;j++){
   float v=(j+r())/368;
   float b=v*(1.78f+.19f*(1-pulse));
   float sb=sin(b),cb=cos(b);
   float frill=v*v*v*v;
   float rr=rad*sb*(1+(.023f*edge+.013f*flute)*sb+frill*(.026f*sin(3*u+2*v+phase)+.026f*sin(5*a+cycle)));
   float yy=-ht*cb-.09f+frill*(.038f*edge+.014f*flute+.012f*cos(5*a+cycle)+.005f*sin(5*u));
   V p={rr*ca,yy,rr*sa};
   float top=powf(sat(1-abs(cb*.93f+sa*sb*.32f)),6);
   float intensity=(.021f+.135f*top+.022f*edge+.045f*seam2+.16f*seam)*sb*focal;
   float iridescence=.4f+.32f*ca+.15f*sin(a*6+b*4+phase);
   V c=mix(ice,blue,iridescence);
   put(p,c,intensity*(.41f+r()));
   if(r()<.012f)put(p,white,.24f+r()*1.84f);
   if(v>.89f){
    float l=(v-.89f)/.11f;
    float weight=.17f+.62f*powf(l,9)+.21f*sq(cos(l*5+3*u));
    put(p,mix(ice,ember,.36f*edge+.21f),weight);
   }
   if(j%4==0)put(p*.93f,blue,.055f*sb);
  }
  for(int j=0;j<90;j++){
   float v=r(),b=1.64f+v*.22f+(1-pulse)*.11f;
   float rr=rad*sin(b)*(.87f+.09f*cos(5*u+v*4));
   put({ca*rr,-ht*cos(b)-.084f+.058f*edge+.022f*sin(5*u+phase+v*3),sa*rr},mix(ice,ember,.48f+.33f*sin(4*u)),.048f);
  }
 }
 // Branching radial canals.
 for(int i=0;i<32;i++)for(int side=-1;side<=1;side++){
  float a=i*T/32;
  for(int j=1;j<600;j++){
   float v=j/600.f,k=v*1.65f+.06f;
   float b=a+.035f*sin(k*4+phase+a*2)+side*max(0.f,v-.44f)*.22f+.004f*cos(k*27+phase);
   float rr=rad*sin(k)*.967f;
   if(side&&v<.44f)continue;
   put({rr*cos(b),-.09f-ht*cos(k)*.965f,rr*sin(b)},i%4==0?V{4,1,.4}:ice,v*(side==0?.4f:.2f));
  }
 }
 // Four lobes in the inner bell.
 for(int l=0;l<4;l++)for(int j=0;j<24000;j++){
  float a=T*r(),b=.5*PI*l+.13f*sin(phase);
  float rr=.118f+.022f*r.g()+.02f*cos(a*4+cycle);
  V p=V{.14f+rr*cos(a),-.16f-.081f*sin(2*a+cycle*.0f)+.024f*r.g(),.57f*rr*sin(a)}.ry(b);
  put(p,mix(ember,mauve,.58f),r()*.148f);
 }
 // Soft, continuously folded oral arms.
 for(int i=0;i<9;i++){
  float a=T*i/9.0f,L=.85f+.63f*r(),offset=r()*T;
  for(int j=0;j<1250;j++){
   float v=j/1250.f,y=L*v;
   float phi=cycle-3.9f*v+offset;
   float twist=17*v+offset+.5f*sin(phi)+.4f*sin(10*v+phase);
   float core=.072f+.085f*sin(7*v+offset-.36f*cos(phase))+.09f*(1-v);
   float width=(.12f+.046f*sin(14*v+offset-.43f*cos(phase)))*powf(1-v,.66f);
   float x=core*cos(a)+.072f*sin(7*y-1.1f*sin(phase)+offset)+y*.046f*sin(6*y-phase);
   float z=core*sin(a)+.068f*cos(8*y+offset+.68f*sin(phase));
   for(int k=0;k<32;k++){
    float u=(k+r())/16-1,edge=abs(u);
    float frill=.036f*edge*edge*sin(123*v+2*u+offset+4*sin(24*v+phase)+2*sin(phi));
    float w=width*u+frill,theta=twist+.37f*edge*sin(88*v+offset+4*u+phase)+.21f*cos(23*v+phi);
    V p={x+w*cos(theta),y-.082f+frill+.017f*u*sin(91*v+offset+phase),z+w*sin(theta)};
    put(p,mix(blue,i%3==0?ember:ice,edge),(.099f+.29f*powf(edge,6))*(1-v));
   }
  }
 }
 // Flexible trailing filaments with a phase lag down their length.
 for(int i=0;i<240;i++){
  float a=T*i/240,ca=cos(a),sa=sin(a),strength=.072f+.48f*powf(r(),4);
  float L=.49f+1.21f*r()+.22f*sa,dd=.04f*r.g(),off=r()*T;
  float b=.07f+.13f*r(),rnd=.22f*r.g();
  V c= i%7==0 ? V{1,.40,.17}:mix(blue,ice,r());
  for(int j=0;j<1320;j++){
   float v=j/1320.f,y=v*L;
   float pulsePast=.5f+.5f*sin(cycle-3.2f*y-.52f*cos(cycle-3.2f*y));
   float rr=(.51f+.105f*pulsePast)*(.94f-.43f*sm(y/.85f)+dd);
   float bend=1-exp(-y*3);
   float x=rr*ca+bend*(rnd+.084f*cos(5*y+phase+a*2)+b*sin(3.7f*y+off+.68f*cos(phase))+.09f*sin(4*y-phase));
   float z=rr*sa+.14f*bend*cos(5*y+off+.78f*sin(phase));
   float yy=y-.009f+.023f*sin(a*14)+.038f*(1-pulsePast)+.014f*sin(7*y+off)*bend;
   float iv=1-v*v;
   if(i%6==0)x+=.009f*sin(69*y+off+cycle)*bend;
   put({x,yy,z},c,strength*iv*(.66f+.52f*sq(sin(v*10-2*phase+off))));
   if(i%5==0&&j%44==0)put({x,yy,z},white,iv*1.5f);
  }
 }
 return img.finish(1.72,.112);
}
int main(int argc,char**argv){
 int w=atoi(argv[1]),h=w*5/4,n=atoi(argv[2]);float t=argc>3?atof(argv[3]):0;
 #pragma omp parallel for ordered schedule(dynamic)
 for(int i=0;i<n;i++){
  auto a=draw(w,h,t+i/(float)n);
  #pragma omp ordered
  fwrite(a.data(),1,a.size(),stdout);
 }
}
