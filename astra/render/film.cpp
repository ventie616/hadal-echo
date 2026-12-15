#include <bits/stdc++.h>
#include <sys/mman.h>
#include <fcntl.h>
using namespace std;
using u8=unsigned char;
const int W=1536,H=720;
float sat(float x){return min(1.f,max(0.f,x));}
float sq(float x){return x*x;}
float smooth(float x){x=sat(x);return x*x*(3-2*x);}
struct C{
 float r,g,b;
 C operator+(C q){return {r+q.r,g+q.g,b+q.b};}
 C operator*(float f){return {r*f,g*f,b*f};}
 void operator+=(C q){r+=q.r;g+=q.g;b+=q.b;}
};
u8 *land,*ball;float peaks[400];
C read(u8* c){return {float(c[0]),float(c[1]),float(c[2])};}
C samp(u8*data,int w,int h,int s,float x,float y,float &a){
 if(x<0||y<0||x>=w-1||y>=h-1){a=0;return {};}
 int i=x,j=y;float u=x-i,v=y-j;
 auto p=data+(i+w*j)*s,q=p+w*s;
 if(s==4)a=((1-u)*(p[3]*(1-v)+q[3]*v)+u*(p[7]*(1-v)+q[7]*v))/255;
 return (read(p)*(1-u)+read(p+s)*u)*(1-v)+(read(q)*(1-u)+read(q+s)*u)*v;
}
void dot(vector<C>&p,float x,float y,C c){
 if(x<0||y<0||x>=W-1||y>=H-1)return;
 int i=x,j=y,k=j*W+i;x-=i;y-=j;
 p[k]+=c*((1-x)*(1-y));p[k+1]+=c*(x*(1-y));p[k+W]+=c*((1-x)*y);p[k+W+1]+=c*(x*y);
}
vector<u8> draw(int frame){
 float t=frame/24.f;
 mt19937 rng(1414);uniform_real_distribution<float>R(0,1);
 auto r=[&](){return R(rng);};
 vector<C> p(W*H);
 C gold={1,.64,.31},pale={1,.82,.66},pink={1,.37,.13};
 float shake=t<7?0:exp(-(t-7)*5)*9;
 float jx=shake*sin(109*t),jy=shake*cos(175*t);
 float drop=sq(sat((t-1.35)/3.65));
 float age=t-5,hot=age<0?0:exp(-age*4.3f);
 float light=.17+.45*drop+hot*3.2;
 float tx=W*(.5-.47*(1-drop))+jx,ty=H*(.78-.91*(1-drop))+jy;
 float scale=(1+.03*t);
 for(int s=0;s<4900;s++){
  float z=.17+sq(r());
  float x=(r()-0.5)*W*(1+t*.006*z)+.5*W+jx,y=(r()-.55)*H*(1+t*.007*z)+.55*H+jy;
  float l=pow(r(),6)*290*(.8+.2*sin(t*1.61+r()*6.28));
  dot(p,x,y,pale*l);if(l>235)for(int j=-4;j<=4;j++){dot(p,x+j,y,gold*(l/(3+j*j*4)));dot(p,x,y+j,gold*(l/(3+j*j*4)));}
 }
 if(t<9.5){
 for(int i=0;i<19000;i++){
  float tail=r()*r(),dev=r()-.5;
  float px=tx-tail*W*.42,py=ty-tail*H*.91*.42/.47;
  float blur=(.001+sq(tail)*.008)*W*(r()>.91?5:1)*(.2+drop);
  dot(p,px+dev*blur,py-dev*blur,pale*(20*sq(1-tail)*sq(drop)*exp(-max(0.f,age)*10)));
 }
 if(age>=0)for(int i=0;i<6300;i++){
  float a=r()*3.14159f,z=pow(r(),4)*410;
  float x=tx+cos(a)*z*age, y=ty-sin(a)*z*age+47*age*age;
  dot(p,x,y,pale*(r()*570*exp(-age*2)));
 }
 }
 float ending=1-smooth((t-25.55f)/1.85f);
 float flash=exp(-max(age,0.f)*1.1f);
 float z=1.05f+0.013*t;
 if(t>=15.291f)z=1.42-.03*(t-15.3f);
 float distance=2.9*exp(-.29*max(0.f,t-15.3f))+.72;
 float orbit=smooth((t-14.3f)*1.10f)*ending;
 float cx=W*.5+(t<19.30?W*.31*(1-smooth((t-15.3)/4)):0),cy=H*.43;
 float camera=(t<15?1:1-smooth((t-14)/.95)+smooth((t-18.9)/1.8));
 float dark=1-.86*smooth((t-8.6f)*1.1f);
 float scape=camera*(dark+.80*smooth((t-18.9)/1.8))*ending;
 int k=(frame+118)%288;
 u8* src=ball+1152*1152*3*k;
 float rot=.62*sat((19.3-t)/4),cs=cos(rot),sn=sin(rot);
 for(int y=0;y<H;y++)for(int x=0;x<W;x++){
  int n=y*W+x;
  float u=(x-W*.5-jx)/W,v=(y-H*.78-jy)/H,alpha;
  float haze=1/(1+18*sq(u)+14*sq(v));
  C c=p[n]+C{4,6,10}+pink*((light+1.25*orbit)*93*haze)+gold*(105*sq(haze)*light);
  if(t<10){
   float dx=x-tx,dy=y-ty;
   float rr=dx*dx+dy*dy;
   c+=pink*((hot*900+.47*drop*flash*54)/(1+rr/79000));
   c+=pale*(drop*flash*(890/(1+rr/115)+5000/(1+rr/3.45)+hot*4000/(1+rr/4000)));
   c+=gold*(drop*flash*(130+hot*1200)/((1+sq(dy/1.7))*(1+sq(dx/155))));
  }
  if(camera>.0001){
   float a=0;
   C ridge=samp(land,2800,740,4,1968+u*1830/z,452+v*1060/z,a);
   C rock=ridge*(.35+light*1.2+orbit*.6);
   c=c*(1-a)+rock*a+pale*(hot*100);
  }
  p[n]=c*scape;
  if(orbit>0){
   float ax=(x-cx)/(distance*H),ay=(y-cy)/(distance*H);
   C q=samp(src,1152,1152,3,(ax*cs-ay*sn+.5)*1152,(ay*cs+ax*sn+.5)*1152,alpha);
   p[n]+=q*orbit;
  }
 }
 if(t>=8.75&&t<15.5){
  float appear=smooth((t-8.75)/.7f),amp=appear*(1-smooth((t-14.3)/1.15));
  float push=1+7*sq(smooth((t-13.7)/1.8));
  for(int x=0;x<W;x++){
   float u=(x-W*.5)/(W*.77*push);
   if(abs(u)>.5)continue;
   int j=round((u*.50+.5)*400);
   float h=pow(peaks[j],.80)*154*push;
   for(int y=0;y<H;y++){
    float d=y-H*.5f,wave=sq(smooth((t-13.6f)/1.75f));
    float dy=d-180*wave*sin(27*u+t*3);
    float on=(abs(dy)<h&&(x%5)<3)?1:.0;
    p[x+y*W]+=pale*(amp*(155*on+105/(1+dy*dy)));
    float du=abs(abs(u)-.16666f);
    p[x+y*W]+=gold*(amp*(176/(1+sq(du*1100))*(abs(d)<180)+64/(1+sq(d/112)+sq(du*41))));
   }
  }
 }
 vector<u8> out(W*H*3);
 for(int y=0;y<H;y++)for(int x=0;x<W;x++){
  int i=x+y*W;float v=1-.23*(sq(x*2.f/W-1)+sq(y*2.f/H-1));C c=p[i]*v;
  float grain=(r()-.5)*3.2;auto ton=[&](float l){return min(255.f,max(0.f,(l<184?l:184+71*(1-1/(1+(l-184)/71)))+grain));};
  out[3*i]=ton(c.r);out[3*i+1]=ton(c.g);out[3*i+2]=ton(c.b);
 }
 return out;
}
u8 *mapread(char const*name,long size){return (u8*)mmap(0,size,PROT_READ,MAP_SHARED,open(name,O_RDONLY),0);}
int main(int argc,char**argv){
 land=mapread("/tmp/land.rgba",2800*740*4);ball=mapread("/tmp/balls.raw",1152L*1152*3*288);
 fread(peaks,4,400,fopen("/tmp/peaks.bin","r"));
 #pragma omp parallel for ordered schedule(dynamic)
 for(int i=0;i<(argc>1?argc-1:720);i++){
  auto p=draw(argc>1?atoi(argv[i+1]):i);
  #pragma omp ordered
  fwrite(p.data(),1,p.size(),stdout);
 }
}
