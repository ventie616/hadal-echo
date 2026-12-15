import numpy as np
from scipy.io import wavfile
from scipy.signal import butter,sosfilt,fftconvolve
F=32000
np.random.seed(571)
def times(d):return np.arange(int(round(F*d)))/F
def noise(d,lo,hi):
 u=sosfilt(butter(3,[lo,hi],fs=F,btype="bandpass",output="sos"),np.random.randn(round(F*d)))
 return u/u.std()
def put(y,x,start,pan):
 k=round(start*F); z=np.stack((x*np.sqrt(1-pan),x*np.sqrt(1+pan)),1)
 if k+len(z)>len(y):
  n=len(y)-k;y[k:]+=z[:n];y[:len(z)-n]+=z[n:]
 else:y[k:k+len(z)]+=z
def bow(m,d):
 t=times(d);f=440*2**((m-69)/12);o=t*0
 for i in range(5):
  a=np.pi*2*f*(1+np.random.uniform(-.002,.002))*t+np.random.rand()*6.28+.16*np.sin(9*t+i)
  o+=np.sin(a)+.17*np.sin(a*2)+.10*np.sin(a*3)+.057*np.sin(a*4)+.021*np.sin(a*6)
 return o*np.sin(np.pi*t/d)**1.7/3
def felt(m,d):
 t=times(d);a=2*np.pi*440*2**((m-69)/12)*t
 y=0
 for j,v in enumerate([.74,.36,.18,.103,.056,.024,.012]):
  p=a*(j+1)*(1+.00018*(j+1)**2)
  y+=v*(np.sin(p)+.75*np.sin(p*1.0026))*np.exp(-t*(.55+j*.22))
 return y*(1-np.exp(-72*t))*np.minimum(1,(d-t)/.33)
def space(y,wet=.8):
 t=times(6)
 for c in range(2):
  ir=noise(6,80,4300)*np.exp(-t*1.19)*np.minimum(1,t*18)
  ir[:1300]=0;ir/=np.linalg.norm(ir)
  w=fftconvolve(ir,y[:,c]);w[:len(ir)-1]+=w[len(y):];y[:,c]+=wet*w[:len(y)]
def save(y,name):
 wavfile.write('/tmp/'+name+'.wav',F,(np.tanh(y)*31200).astype('int16'))
D=48
y=np.zeros((D*F,2));t=times(D)
for i,c in enumerate([[38,45,53,60,64],[34,41,50,57,60],[29,41,48,55,57],[36,43,50,55,64],[38,45,53,60,65],[34,41,50,57,64],[29,41,48,55,57],[33,45,52,55,62]]):
 for k,m in enumerate(c):put(y,bow(m,10.5)*[.118,.097,.087,.066,.045][k],6*i+k*.18,np.sin(1.69*k)*.5)
for i,a in enumerate([[74,76,81,77],[72,69],[79,76,74],[69,72,76],[74,81,84,86],[81,76,77],[72,76,69],[64,67,69,72]]):
 for j,m in enumerate(a):put(y,felt(m,7)*.079,6*i+[1.6,2.55,3.07,4.5][j],.46*np.cos(m*2.5))
space(y,.62)
for c in range(2):
 m=.64+.36*np.sin(2*np.pi*t/12+c*.5)
 y[:,c]+=(.04*noise(D,33,115)+.018*noise(D,144,562)+.004*noise(D,580,2500))*m*np.minimum(1,np.minimum(t,D-t)*5)
for k in range(162):
 t1=times(.16);f=110+2100*np.random.rand()**3
 put(y,np.sin(np.pi*2*t1*f*(1+.76*t1))*np.exp(-55*t1)*(1-np.exp(-340*t1))*.024,np.random.rand()*D,np.random.uniform(-.88,.88))
save(y,'tide')
y=np.zeros((F*14,2))
for d,st,fn,pan in [(5.2,.09,0,.12),(3.7,4,1,-.3),(5.2,7.05,2,.22)]:
 t=times(d);u=t/d
 f=[155+68*np.sin(u*3.3)-61*u,220-62*np.sin(u*2.8)+17*u,98+47*np.sin(u*3.9)][fn]
 f=f*(1+.005*np.sin(21*t)+.019*np.sin(4*t+.7))
 a=np.cumsum(f)*np.pi*2/F
 x=(.132*np.sin(a)+.101*np.sin(a*2+.09*np.sin(2*t))+.029*np.sin(3*a)+.017*np.sin(a*5)+.009*noise(d,200,700))*np.sin(np.pi*u)**1.68
 put(y,x,st,pan)
space(y,.90);save(y,'call')
