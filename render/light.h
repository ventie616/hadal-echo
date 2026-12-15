#pragma once
#include <bits/stdc++.h>
using namespace std;
constexpr float PI=3.14159265359f,T=2*PI;
inline float sq(float a){return a*a;}
inline float sat(float a){return min(1.f,max(0.f,a));}
inline float sm(float a){a=sat(a);return a*a*(3-2*a);}
inline float mix(float a,float b,float t){return a+(b-a)*t;}
struct V{
 float x,y,z;
 V operator+(V a)const{return{x+a.x,y+a.y,z+a.z};}
 V operator-(V a)const{return{x-a.x,y-a.y,z-a.z};}
 V operator*(float a)const{return{x*a,y*a,z*a};}
 V operator*(V a)const{return{x*a.x,y*a.y,z*a.z};}
 void operator+=(V a){x+=a.x;y+=a.y;z+=a.z;}
 V rx(float a)const{return{x,y*cosf(a)-z*sinf(a),y*sinf(a)+z*cosf(a)};}
 V ry(float a)const{return{x*cosf(a)+z*sinf(a),y,z*cosf(a)-x*sinf(a)};}
 V rz(float a)const{return{x*cosf(a)-y*sinf(a),y*cosf(a)+x*sinf(a),z};}
 float dot(V a)const{return x*a.x+y*a.y+z*a.z;}
 float mag()const{return sqrt(dot(*this));}
 V unit()const{return *this*(1.f/max(.00001f,mag()));}
 V cross(V b)const{return{y*b.z-z*b.y,z*b.x-x*b.z,x*b.y-y*b.x};}
};
V mix(V a,V b,float f){return a+(b-a)*f;}
struct RNG{
 unsigned s;
 float operator()(){s^=s<<13;s^=s>>17;s^=s<<5;return (s>>8)*(1.f/16777216);}
 float g(){return ((*this)()+(*this)()+(*this)()-1.5f)*2;}
};
struct Image {
 int w,h;vector<V>p;
 Image(int w,int h):w(w),h(h),p(w*h){}
 void add(float x,float y,V v){
  if(x<0||x>=w-1||y<0||y>=h-1)return;
  int i=x,j=y,k=i+j*w;
  x-=i;y-=j;
  p[k]+=v*((1-x)*(1-y));p[k+1]+=v*(x*(1-y));p[k+w]+=v*((1-x)*y);p[k+w+1]+=v*(x*y);
 }
 V get(float x,float y){
  x=min(w-1.001f,max(x,0.f));y=min(h-1.001f,max(y,0.f));
  int i=x,j=y,k=i+j*w;
  x-=i;y-=j;
  return (p[k]*(1-x)+p[k+1]*x)*(1-y)+(p[k+w]*(1-x)+p[k+w+1]*x)*y;
 }
 void blur(){
  vector<V>b(w*h);
  for(int y=0;y<h;y++)for(int x=1;x<w-1;x++){int i=x+y*w;b[i]=(p[i-1]+p[i]*2+p[i+1])*.25f;}
  for(int i=w;i<w*h-w;i++)p[i]=(b[i-w]+b[i]*2+b[i+w])*.25f;
 }
 vector<unsigned char> finish(float scale,float bloom,float fade=14.f){
  vector<Image> stack;stack.push_back(*this);
  for(int x=w/2,y=h/2;min(x,y)>5;x/=2,y/=2){
   Image a(x,y);auto &s=stack.back();
   for(int j=0;j<y;j++)for(int i=0;i<x;i++){
    int k=2*(j*s.w+i);a.p[j*x+i]=(s.p[k]+s.p[k+1]+s.p[k+s.w]+s.p[k+s.w+1])*.25f;
   }
   a.blur();stack.push_back(move(a));
  }
  for(int j=stack.size()-2;j>=0;j--){
   auto &a=stack[j],&b=stack[j+1];
   float g=j==0?bloom:1.02f;
   for(int y=0;y<a.h;y++)for(int x=0;x<a.w;x++)a.p[y*a.w+x]+=b.get(x*.5f-.25f,y*.5f-.25f)*g;
  }
  auto tone=[](float x){return 255*(1-1/(1+x+.13f*x*x));};
  vector<unsigned char>out(w*h*3);
  for(int j=0;j<h;j++)for(int i=0;i<w;i++){
   float f=sm(fade*min(.5f-abs(i/(float)w-.5f),.5f-abs(j/(float)h-.5f)));
   int k=w*j+i;auto c=stack[0].p[k]*scale;
   out[3*k]=tone(c.x)*f;out[3*k+1]=tone(c.y)*f;out[3*k+2]=tone(c.z)*f;
  }
  return out;
 }
};
