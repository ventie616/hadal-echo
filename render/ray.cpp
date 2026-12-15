#include "light.h"
const int W=1040;
struct Ray{
 float t;
 // span u, chord v, altitude z
 V position(float u,float v,int part){
  float m=abs(u),f=1-m,r=expf(-sq(m/.131f));
  float x=-.296f+.145f*m+.443f*powf(m,1.73f)-.038f*expf(-sq((m-.124f)/.056f));
  x+=v*powf(f,.836f)*(.547f+.19f*r-.078f*expf(-sq((m-.188f)/.07f)));
  float y=u*(.96f-.15f*sq(cos(t-.94f*m))*m);
  float z=(.065f+.078f*r)*sinf(v*PI)*f+.32f*powf(m,1.7f)*sin(t-1.78f*m-.64f*(.5f+(v-.5f)*sm(f*2.3f)))+.04f*f;
  z+=.029f*expf(-sq((m-.128f)/.032f)-sq((v-.093f)/.06f));
  z+=r*.044f*expf(-sq((v-.289f)/.17f));
  z+=.005f*r*cos(46*v)*sm((v-.35f)*6);
  if(part==1||part==2){
   x=-.285f-v*.169f;
   y=(part==1?1:-1)*(.115f-.028f*sin(PI*v)+.042f*v+.027f*u*(1.24f-v*.85f));
   z=.045f+.05f*sq(v)-.014f*u+.014f*cos(u*2.55f);
  }
  if(part==3){
   x=.357f+v*.873f;y=.036f*sin(v*4+t)*v+.009f*u*(1-v*.8f);
   z=.039f-.091f*v+.054f*v*sinf(t-4*v);
  }
  if(part==4){
   x=.208f+.201f*v+.06f*sin(v*PI);y=u*.019f*(1-v);z=.05f+.055f*sm(2*v)*sm(2-2*v);
  }
  return V{x,y,z}.rz(-.68f+.085f*sin(t)).rx(.677f+.136f*cos(t)).rz(-.065f);
 }
 vector<float>zbuf;
 vector<unsigned char>p;
 Ray(float t):t(t),zbuf(W*W,-30),p(W*W*4){}
 void draw(int part){
  RNG random{1455453};
  int N=part==0?1610:42,M=part==0?700:(part==3?900:182);
  V L=V{-.31f,-.74f,.76f}.unit();
  for(int i=-N;i<=N;i++){
   float u=i/(float)N,m=abs(u);
   for(int j=0;j<=M;j++){
    float v=j/(float)M;
    V a=position(u,v,part);
    int x=W*(.458f+.46f*a.x),y=W*(.50f+.46f*a.y);
    if(x<1||y<1||x>=W-2||y>=W-2)continue;
    V du=position(clamp(u+.002f,-1.f,1.f),v,part)-a;
    V dv=position(u,clamp(v+.002f,0.f,1.f),part)-a;
    V n=dv.cross(du).unit();
    if(n.z<0)n=n*-1.f;
    float l=sat(n.dot(L)),spec=powf(l,13);
    float rim=.54f*sq(1-n.z)+.38f*expf(-v*47.f);
    float side=.28f+.39f*sat(.44f-a.y);
    float band=sm((v-.12f)*23)*sm((.205f+powf(sat(.43f-m)*3,2)*.13f-v+.024f*sinf(16*m))*29)*sm((m-.13f)*17)*sm((.55f-m)*12);
    float speck=expf(-sq((m-.19f)/.032f)-sq((v-.4f)/.175f));
    float g=powf(random(),16)*.038f;
    float fleck=powf(sat(.55f+.29f*sin(39*u+24*v+2*sin(33*v))+.29f*cos(38*v+10*u)),6)*speck;
    float light=sat(side*(.12f+.235f*l+.34f*spec+.86f*rim+.94f*band+.33f*fleck+g));
    if(part==0){
     float eye=expf(-sq((m-.133f)/.012f)-sq((v-.082f)/.022f));
     light=light*(1-eye)+.08f*eye;
    }else if(part==3)light=.054f;
    else light*=.71f;
    V c={3+light*97,13+light*173,22+light*175};
    for(int Y=y;Y<=y+1;Y++)for(int X=x;X<=x+1;X++){
     int k=Y*W+X;
     if(a.z>zbuf[k]){
      zbuf[k]=a.z;
      p[4*k]=c.x;p[4*k+1]=c.y;p[4*k+2]=c.z;p[4*k+3]=255;
     }
    }
   }
  }
 }
};
int main(int argc,char**argv){
 int count=atoi(argv[1]);
 #pragma omp parallel for ordered schedule(dynamic)
 for(int i=0;i<count;i++){
  Ray ray(T*i/count);
  for(int j=0;j<5;j++)ray.draw(j);
  #pragma omp ordered
  fwrite(ray.p.data(),1,ray.p.size(),stdout);
 }
}
