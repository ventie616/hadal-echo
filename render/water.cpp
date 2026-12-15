#include "light.h"
float lut[1024][1024];
float n(float x,float y){
 int i=floorf(x),j=floorf(y);
 float u=x-i,v=y-j;
 u=u*u*(3-2*u);v=v*v*(3-2*v);
 int i1=(i+1)&1023,j1=(j+1)&1023;i&=1023;j&=1023;
 return (lut[i][j]*(1-u)+lut[i1][j]*u)*(1-v)+(lut[i][j1]*(1-u)+lut[i1][j1]*u)*v;
}
float fb(float x,float y,int layers=6){
 float a=.58f,z=0;
 for(int j=0;j<layers;j++){
  z+=n(x,y)*a;a*=.56f;
  float u=x*1.69f-y*1.085f;
  y=x*1.085f+y*1.69f;x=u;
 }
 return z;
}
float ridge(float x,float y){
 float s=0,wt=1,am=.47;
 x+=.38f*n(x*1.32,y*1.32);
 y+=.23f*n(x*1.41,y*1.41);
 for(int i=0;i<10;i++){
  float f=(1-abs(n(x,y)));f=f*f;f*=wt;
  s+=am*f;
  wt=min(1.f,f*1.91f+.12f);
  float xx=1.66f*x-1.21f*y;y=1.21f*x+1.66f*y;x=xx;
  am*=.51f;
 }
 return s;
}
int main(int argc,char**argv){
 int mode=atoi(argv[1]),W=atoi(argv[2]),H=W*5/8;
 RNG rng{4645};for(auto &row:lut)for(auto &a:row)a=2*rng()-1;
 Image pic(W,H);
 #pragma omp parallel for
 for(int j=0;j<H;j++){
  float y=j/(float)H;
  RNG R{56u+j*103u};
  for(int i=0;i<W;i++){
   float x=i/(float)W;V c{};
   float grain=R.g();
   if(mode==0||mode==1){
    bool deep=mode==1;
    float cx=deep?.53f:.62f;
    float u=(x-cx)*1.6f,v=y+.23f;
    float angle=atan2(u,v);
    float distance=sqrt(u*u+v*v);
    float beam=fb(angle*7+3,2,5)*.53f+fb(angle*23,6+distance*.55,5)*.25f+.15f*fb(angle*89,9,3);
    float dim=sat(1.07f-.96*y);
    float halo=expf(-sq(u*1.7f)/(1+2*y));
    float haze=1+.124f*fb(x*6,y*2.95f);
    float light=haze*halo*(.86f+.65f*beam+.59f*sq(beam));
    if(deep){
     float shafts=max(0.f,.7f+beam*.78f);
     c=V{1,7,17}+V{4,41,57}*(dim*haze)+V{12,106,100}*(light*(.23f+dim*.72f))+V{41,115,123}*(shafts*exp(-2*y-4.5*u*u));
    }else{
     float surf=sm((.26f-y-.22f*sq(u)+.027f*fb(x*16,y*13))/.13f);
     float a=(x-cx)*7.4f/(.15f+y*2.37f)+12;
     float b=4/(.184f+2.5f*y);
     float w=fb(a*.37f+8,b*.58f);
     float ripple=fb(a+w,b*1.36f+.63f*fb(a,b),7);
     float spec=.47f+.76f*ripple+.30f*w;
     float spec2=(sat(.71f-abs(ripple+.28f)*3.f));
     float sun=exp(-sq(u*4.6f)-y*5);
     c=V{1,6,17}+V{2,24,38}*(dim*dim*haze)+V{5,69,97}*(dim*light)
       +V{5,81,83}*(light*powf(dim,4))+V{93,142,136}*(sun*(.86f+beam)*(.95f-.31f*surf));
     c=c+V{28,114,124}*(surf*halo*(.5f+spec*1.11f+spec2*.21f)) +V{98,101,88}*(sun*surf*powf(sat(spec),4));
     c=c*(1-.37f*surf*(1-spec));
    }
    c=c*(.76f+.24f*sq(sat(1-abs(u)*.64f)));
   }else{
    float u=(x-.605f)*1.6f;
    float neb=fb(x*5+1.3f*fb(x*3,y*4),y*4,8);
    float haze=exp(-3*u*u-2*y);
    if(mode==2)c=V{3,4,14}+V{14,41,98}*(haze*(.82f+.33f*neb))+V{31,10,41}*(y*.79f+.33f*neb);
    else c=V{2,4,11}+V{5,34,53}*(haze*(1+.31f*neb))+V{6,7,14}*(sat(neb)+.18f);
   }
   pic.p[j*W+i]=c;
  }
 }
 if(mode==1||mode==0){
 int slices=mode?2300:1150;
 vector<float>z(W*slices);
 #pragma omp parallel for
 for(int j=0;j<slices;j++)for(int i=0;i<W;i++){
  float x=i/(float)W,d=j/(float)slices;
  float a=ridge(6.f*x+14,6*d+8);
  float side=abs(x-.52f+.10f*sin(7*d+2.14f));
  float hill=powf(side*2,1.91f);
  float levels=.20f*cos(16*d-.7f)+.24f*sin(6*d+1.71f);
  float h=-.15f+d*.595f+hill*(.47f+levels)+.32f*a+.22f*a*hill+.116f*fb(9*x,6*d);
  if(!mode)h=h*.64f-.18f+.07f*sin(d*13)+.075f*x; h-=1.65f*powf(1.f-d,9);
  z[j*W+i]=H*h;
 }
 #pragma omp parallel for
 for(int i=1;i<W-1;i++){
  int yy=0;float x=i/(float)W;
  for(int j=1;j<slices-1;j++){
   int k=i+j*W;if(z[k]<yy)continue;
   float d=j/(float)slices,nx=(z[k-1]-z[k+1])*.45f,ny=(z[k-W]-z[k+W])*.46f;
   float s=sat(((.55f-x)*nx+.61f*ny+.47f)/sqrtf(1+nx*nx+ny*ny));
   float reflected=.80f*powf(s,3.f)*(.35f+.65f*sat(1-abs(x-.53f)));
   float fog=mode?powf(d,2.1f)*.84f:powf(d,3.f)*.69f;
   V tint=mode?V{3,55,63}:V{5,35,50};
   V base=V{1,4,9}+tint*(reflected*(.58f+d*.52f)) + V{1,6,11}*d;
   while(yy<z[k]&&yy<H){
    auto&col=pic.p[(H-1-yy)*W+i];
    col=mix(base,col,fog);
    yy++;
   }
  }
 }
 }
 for(int i=0;i<H*W;i++){
  V c=pic.p[i]+V{1,1,1}*(rng.g()*1.3);
  for(float l:{c.x,c.y,c.z})putchar((int)clamp(l,0.f,255.f));
 }
}
