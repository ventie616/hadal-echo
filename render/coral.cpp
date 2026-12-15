#include "light.h"
V rose{1,.14,.28}, pearl{1.35,.72,.39},indigo{.18,.083,1},frost{.18,.9,.99},purple{.74,.12,.97};
vector<unsigned char> scene(int w,float time){
 int h=w;
 Image im(w,h);
 float t=time*T;
 RNG rng{22351};
 auto flower=[&](float size,float x,float y,float offset,int arms,V c0,V c1,V lum){
  float pulse=.62f+.38f*sin(t+offset);
  auto put=[&](V p,V c,float v){
   V q=p.rx(-.32f).rz(-.26f+.16f*sin(t+offset));
   float m=size/(1-q.z*.28f);
   float X=w*(x+m*q.x),Y=w*(y+m*q.y);
   im.add(X,Y,c*(sq(w/1024.f)*v*size*2.2f*sat(.78f+.59f*q.z)));
  };
  for(int a=0;a<arms;a++){
   float ang=T*a/arms*2.618034f,sa=sin(ang),ca=cos(ang),L=.59f+.56f*rng(),theta=rng()*T;
   float open=.18f+1.72f*powf(a/(float)arms,.89f);
   float curl=1.27f*rng()+.45f;
   V base=mix(c0,c1,.19f+.73f*rng());
   float bias=rng();
   V center={.064f*ca,0,.064f*sa};
   float length=.99f*L;
   int cnt=500;
   for(int i=0;i<=cnt;i++){
    float u=i/(float)cnt;
    float s=t+offset+theta+u*4;
    float b=open*(.41f+.64f*sm(u*2))+curl*sq(u)*(.66f+.38f*sin(t+theta))+.18f*cos(s)-.08f;
    V tangent=V{sinf(b)*ca,-cosf(b),sinf(b)*sa};
    center+=tangent*(length/cnt);
    V p=center+V{.14f*u*sin(3*u+t+offset),-.029f*u*sin(t*2+theta),.06f*u*cos(3*u+t+ang)};
    float f=.29f+.71f*powf(.5f+.5f*cos(6*u-2*t+theta),4);
    float strength=(.15f+f*.85f)*(.28f+.72f*bias);
    V col=mix(base,lum,powf(u,6)*.86f);
    V orth=V{sa,0,-ca}.ry(.66f*sin(u*5+theta+.45f*sin(t)));
    for(int k=-3;k<=3;k++)put(p+orth*(.00175f*k*(1.2f-u)),col,.065f+.052f*strength);
    if(i%6==0){
     float width=.054f*powf(sin(3.10f*u),.64f)*(.85f+.31f*sin(u*16+theta));
     for(int side:{1,-1}){
      float r=width*(.8f+.29f*rng());
      V q;
      for(int j=0;j<24;j++){
       float v=j/23.f;
       q=p+orth*(r*v*side)+tangent*(r*(v*.84f+v*v*.47f));
       put(q,col,(.025f+v*.073f)*(.65f+strength));
      }
      put(q,lum,.43f*strength);
     }
    }
    if(i==cnt){
     for(int k=0;k<350;k++)put(p+V{rng.g(),rng.g(),rng.g()}*.004f,lum,.21f+.27f*f);
    }
   }
  }
  for(int i=0;i<155;i++){
   float ang=T*i/155.f;
   for(int j=0;j<590;j++){
    float v=j/590.f, Y=(1.4f*v-.014f);
    float rr=.055f+.037f*cos(12*v+ang*3)+.17f*v*v;
    float X=rr*cos(ang+v*2)+.107f*sin(5*v-.54f*sin(t+offset))*sm(v*8)-.36f*Y;
    float Z=rr*sin(ang+v*2);
    V root=V{X,Y,Z};
    put(root,mix(c0,c1,.6f+.39f*cos(ang*5)),(.026f+.035f*powf(.5f+.5f*sin(19*v-t*2+ang),6))*(1-v));
   }
  }
  for(int j=0;j<4700;j++){
   float a=T*rng(),L=rng(),d=.76f*rng();
   V p=V{d*cos(a),-1.5f*L,d*sin(a)};
   p.x+=.15f*L*sin(t+L*4+offset);
   float f=powf(sat(.5+.5*cos(t*2+offset+17*L)),3)*powf(rng(),6);
   put(p,mix(lum,c1,d),f*2.7f);
  }
 };
 flower(.21f,.24f,.92f,4,65,indigo,rose,pearl);
 flower(.24f,.83f,.83f,2,80,indigo,purple,frost);
 flower(.43f,.54f,.637f,0,123,indigo,rose,pearl);
 return im.finish(1.46f,.24f,15);
}
int main(int argc,char**argv){
 int w=atoi(argv[1]),n=atoi(argv[2]);float t=argc>3?atof(argv[3]):0;
 #pragma omp parallel for ordered schedule(dynamic)
 for(int i=0;i<n;i++){
  auto a=scene(w,t+i/(float)n);
  #pragma omp ordered
  fwrite(a.data(),1,a.size(),stdout);
 }
}
