#include <bits/stdc++.h>
using namespace std;
const float tau=2*M_PI;
struct V{
 float x,y,z;
 V rz(float a)const{return {x*cos(a)-y*sin(a),y*cos(a)+x*sin(a),z};}
 V rx(float a)const{return {x,y*cos(a)-z*sin(a),z*cos(a)+y*sin(a)};}
 V ry(float a)const{return {x*cos(a)+z*sin(a),y,z*cos(a)-x*sin(a)};}
};
float sat(float x){return min(1.f,max(x,0.f));}
float sq(float x){return x*x;}
struct FloatMap{
 int w;vector<float>a;
 FloatMap(int x):w(x),a(w*w){}
 void add(float x,float y,float v){
  int i=int(x),j=int(y);
  if(i<0||j<0||i>=w-1||j>=w-1)return;
  x-=i;y-=j;int k=i+w*j;
  a[k]+=v*(1-x)*(1-y);a[k+1]+=v*x*(1-y);a[k+w]+=v*(1-x)*y;a[k+w+1]+=v*x*y;
 }
 float get(float x,float y){
  int i=int(x),j=int(y);
  if(i<0||j<0||i>=w-1||j>=w-1)return 0;
  x-=i;y-=j;int k=i+w*j;
  return (a[k]*(1-x)+a[k+1]*x)*(1-y)+(a[k+w]*(1-x)+a[k+w+1]*x)*y;
 }
 void blur(){
  vector<float>b(w*w);
  for(int y=0;y<w;y++)for(int x=1;x<w-1;x++){int k=x+w*y;b[k]=(a[k-1]+a[k]*2+a[k+1])*.25;}
  for(int k=w;k<w*w-w;k++){a[k]=(b[k-w]+2*b[k]+b[k+w])*.25;}
 }
};
vector<unsigned char> frame(int W,float time,int shape){
 mt19937 rng(171);uniform_real_distribution<float> unif(0,1);normal_distribution<float> norm(0,1);
 auto R=[&](){return unif(rng);};auto G=[&](){return norm(rng);};
 float sc=.35*W,turn=time*tau;
 FloatMap m(W);
 int N=shape==1?1450:1200;
 for(int i=0;i<N;i++){
  float f=R(),t=f*tau,delta=.014*G(),st=.0015+pow(R(),6)*.17;
  float loose=pow(R(),12),rad=1+delta+.061*sin(t*6+turn)+.09*loose*G();
  float offset=loose*G()*.18;
  float base=R()*tau;
  float start=R()*tau,len=R(),fine=G();
  bool particle=R()<.47;
  int count=particle?155:1350;
  float phase=turn+base;
  float heading=t+.23*cos(turn)+.02*fine;
  float rad2=rad+.023*sin(7*heading+turn);
  for(int j=0;j<count;j++){
   float a=tau*j/count;
   if(particle) a+=.58*sin(turn+base)+.003*G();
   float ca=cos(a),sa=sin(a);
   float s=a*2+heading*2+.28*sin(turn-a);
   float b=heading+.64*sin(s+.27*sin(turn))+turn*.22-.22*turn;
   float rr=rad2*(1+.026*sin(3*a+heading*4)+.018*cos(6*a+heading*5-turn));
   V P;
   if(shape==0){
    P=V{rr*ca,rr*sa*.32f,rr*sa*.96f}.rz(heading+.44*sin(heading*3+.54*sin(turn))).ry(.29+.17*sin(heading*3-turn)).rx(.35).rz(-1.44);
   }else if(shape==1){
    float u=rr*(.72+.32*cos(b));
    P=V{u*ca,u*sa,.49f*sin(b)+.36f*cos(3*a+.33*sin(turn))}.rx(.99+.16*sin(turn)).ry(-.21).rz(-.45);
   }else{
    P=V{rr*ca,rr*sa*.32f,rr*sa*.94f}.rx(.62*sin(heading*2-turn)).rz(heading+.76*sin(heading*2+sin(turn)*.46)).ry(.12*cos(turn)).rx(.19).rz(-.46);
   }
   float scale=sc*(1+.08*P.z);
   float x=.5*W+P.x*scale,y=.5*W+P.y*scale;
   float v=st*(.5+sq(cos(a+heading+turn)))*sq(.8+.47*P.z)*(.14+.86*sq(cos(a*1.5+heading-turn)));
   v*=.35+.65*sq(cos(heading*5-.5*turn));
   if(particle){
    float d=.015+.10*loose;
    x+=sc*G()*d;y+=sc*G()*d;
    v*=90*pow(R(),4);
   }
   m.add(x,y,v*sq(W/1024.f));
  }
 }
 vector<FloatMap> levels;
 levels.push_back(move(m));
 for(int w=W/2;w>=8;w/=2){
  FloatMap t(w);auto &p=levels.back();
  for(int y=0;y<w;y++)for(int x=0;x<w;x++){int k=2*(x+y*p.w);t.a[y*w+x]=(p.a[k]+p.a[k+1]+p.a[k+p.w]+p.a[k+1+p.w])*.25;}
  t.blur();levels.push_back(move(t));
 }
 vector<unsigned char> pix(W*W*3);
 for(int y=0;y<W;y++)for(int x=0;x<W;x++){
  float f=levels[0].a[y*W+x],bloom=0;
  float u=x+.5,v=y+.5;
  for(int j=1;j<levels.size();j++){u*=.5;v*=.5;bloom+=levels[j].get(u-.5,v-.5)*(.16+.025*j);}
  float alpha=sat(12*(.5f-max(abs(x/(float)W-.5f),abs(y/(float)W-.5f))));
  float intensity=7.8*max(0.f,f+.62f*bloom);
  int k=(x+y*W)*3;
  auto tonemap=[&](float a){return 255*(1-1/(1+a+a*a*.2f))*alpha;};
  pix[k]=tonemap(intensity*2.4);pix[k+1]=tonemap(intensity*1.04);pix[k+2]=tonemap(intensity*.49);
 }
 return pix;
}
int main(int argc,char**argv){
 int W=atoi(argv[1]),shape=atoi(argv[2]),N=atoi(argv[3]);float time=argc>4?atof(argv[4]):0;
 #pragma omp parallel for ordered schedule(dynamic)
 for(int i=0;i<N;i++){
 auto f=frame(W,time+i/(float)N,shape);
 #pragma omp ordered
 fwrite(f.data(),1,f.size(),stdout);
 }
}
