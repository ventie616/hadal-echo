#include <bits/stdc++.h>
using namespace std;
const int W=5400,H=1420,N=4200;
float lut[1024][1024];
float n(float x,float y){
 int i=floor(x),j=floor(y);
 float u=x-i,v=y-j;
 u=u*u*(3-2*u);v=v*v*(3-2*v);
 int i1=(i+1)&1023,j1=(j+1)&1023;i&=1023;j&=1023;
 return (lut[i][j]*(1-u)+lut[i1][j]*u)*(1-v)+(lut[i][j1]*(1-u)+lut[i1][j1]*u)*v;
}
float terrain(float x,float y){
 float s=0,wt=1,am=.44;
 x+=.26*n(x*1.6,y*1.6);
 y+=.26*n(x*1.5,y*1.5);
 for(int i=0;i<11;i++){
  float f=(1-abs(n(x,y)));f=f*f;f*=wt;
  s+=am*f;
  wt=min(1.f,f*1.62f+.08f);
  float xx=1.66*x-1.21*y; y=1.21*x+1.66*y;x=xx;
  am*=.488;
 }
 return s;
}
float z[N][W];
unsigned char col[H][W][4];
float sat(float x){return min(1.f,max(x,0.f));}
float sq(float x){return x*x;}
int main(int argc,char**argv){
 srand(atoi(argv[1]));for(auto &row:lut)for(auto &x:row)x=2.*rand()/RAND_MAX-1.;
 #pragma omp parallel for
 for(int j=0;j<N;j++)for(int i=0;i<W;i++){
  float x=i/(float)W-.706,y=j/(float)N;
  float v=terrain(x*6+4,y*6+4);
  float basin=abs(x+.045*sin(12*y)-.047*(1-y));
  float d=sat(basin*3.5+.22f);
  float hill=(.20+.52*v)*(.3+.7*d);
  float f=.28*exp(-sq((y-.77)/.128))+.38*exp(-sq((y-.40)/.095))+.52*exp(-sq((y-.12)/.116));
  z[j][i]=H*(.32+f*hill*1.12+.30*v*d+.18*d-.75*pow(1.-y,2.9));
 }
 #pragma omp parallel for
 for(int i=1;i<W-1;i++){
  int y0=0;
  float x=i/(float)W-.706;
  for(int j=1;j<N-1;j++){
   if(z[j][i]<y0)continue;
   float d=j/(float)N;
   float dx=(z[j][i+1]-z[j][i-1])*.66;
   float dy=(z[j+1][i]-z[j-1][i])*.53;
   float sx=-x,sy=1.02-d,sz=.31;
   float a=1/sqrt(sx*sx+sy*sy+sz*sz);
   sx*=a;sy*=a;sz*=a;
   float l=sat((sz-dx*sx-dy*sy)/sqrt(1+dx*dx+dy*dy));
   float shadow=1;
   for(float k=1.5;k<4300;k*=1.12){
    int ix=i+round(k*sx),jy=j+round(k*sy);
    if(ix<0||jy>=N||ix>=W)break;
    float diff=(z[jy][ix]-z[j][i])/k;
    shadow=min(shadow,sat((sz-diff)*8.f+.62f));
    if(shadow==0)break;
   }
   float glow=exp(-abs(x)*3.3);
   float luma=(.34+.66*shadow)*(.52+.48*glow)*pow(l,1.36)*(.74+.26*d);
   float fog=pow(d,2.4)*(.22+.78*glow), light=.9*glow+.1;
   float r=9+fog*225+luma*210+glow*d*13,g=9+fog*106+luma*113+glow*d*5,b=11+fog*54+luma*72;
   while(y0<=z[j][i]&&y0<H){
    auto c=col[H-1-y0++][i];
    c[0]=min(255.f,r);c[1]=min(255.f,g);c[2]=min(255.f,b);c[3]=255;
   }
  }
 }
 fwrite(col,1,sizeof(col),stdout);
}
