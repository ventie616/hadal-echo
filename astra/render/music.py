import numpy as np, scipy.signal as s
from scipy.io import wavfile
np.random.seed(43)
F=44100
def ts(d):return np.arange(round(F*d))/F
def noise(d,hz,l=26):
 t=ts(d);x=s.sosfilt(s.butter(3,[l,hz],fs=F,btype='band',output='sos'),np.random.normal(size=t.shape))
 return x/np.std(x)
def put(y,when,x,pan=0):
 i=round(when*F);a=y[i:i+len(x)];a+=np.array([np.sqrt(1-pan),np.sqrt(1+pan)])*x[:len(a),None]
def tones(y,start,m,d,v,pad=False,pan=0):
 f=440*2**((m-69)/12);t=ts(d)
 if pad:
  a=(1-np.exp(-t*1.6))*np.minimum(1,(d-t)/2.3)*(.88+.12*np.cos(t*2.9))
  out=0
  for j in range(5):
   u=2*np.pi*t*f*(1+np.random.uniform(-.0035,.0035))+.23*np.sin(t*4+4*j)+np.random.uniform(0,6)
   out=out+np.sin(u)+.39*np.sin(u*2)+.12*np.sin(u*3)+.075*np.sin(u*4)+.042*np.sin(u*6)
  out/=2.2
 else:
  u=2*np.pi*t*f;out=0
  for h,z in enumerate([1,.46,.22,.16,.07,.04,.018],1):
   a1=u*h*(1+.00015*h*h);out+=z*(np.sin(a1)+.7*np.sin(a1*1.0019))*np.exp(-t*(.67+.26*h))*.59
  a=(1-np.exp(-t*135))*np.minimum(1,(d-t)/.09)
 put(y,start,v*out*a,pan)
def reverb(y):
 for c in range(2):
  t=ts(4);imp=noise(4,6500,140)*np.exp(-t*1.74)*np.minimum(t*26,1)
  imp[:1100]=0;imp/=(np.linalg.norm(imp)*1.8)
  y[:,c]+=s.fftconvolve(y[:,c],imp)[:len(y)]
 return y
def bed(d):
 y=np.zeros((F*d,2))
 for i in [0,1]:
  t=ts(d);y[:,i]=.019*noise(d,360,52)*(.56+.44*np.sin(.93*t+i))+.004*noise(d,5900,580)
 return y
def save(y,name):
 fade=ts(len(y)/F)
 y*=np.minimum(1,fade*1.5)[:,None]*np.minimum(1,(fade[-1]-fade)*.52)[:,None]
 wavfile.write('/tmp/'+name+'.wav',F,(np.tanh(y*1.08)*30900).astype('int16'))
chords=[[38,45,53,60,64,69],[34,41,53,57,60,65],[29,41,48,55,57,64],[36,43,50,55,60,64]]
y=bed(30)
for st,m,v in [(0,38,.08),(0,45,.07),(0,57,.055),(0,65,.03),(1,76,.019)]:tones(y,st,m,5,v,True)
for st,m in [(.14,74),(1.5,81),(2,76),(3.08,77)]:tones(y,st,m,5,.11,False,.35*np.sin(st*3))
for j,st in enumerate([7.3,11.3,15.3,19.3,23.3,27.3]):
 for k,m in enumerate(chords[[0,1,2,3,1,0][j]]):
  tones(y,st+k*.035,m,6.6,[.033,.042,.076,.1,.069,.031][j],True,.51*np.sin(2*k+j*4))
 for k,mi in enumerate([0,2,3,4,1,2,4,3,1,3,2,4,1,2,3,4][:16 if j in [2,3] else 0]):
  tones(y,st+.25*k,chords[j][mi]+12,2,.063 if k%4 else .1,False,.4*np.sin(k))
for st,m in [(8,74),(9.25,81),(9.75,76),(10.8,77),(12.5,72),(13.8,69),(15.3,74),(16.55,81),(17.05,76),(18.05,77),(19.3,79),(20.55,84),(21.05,81),(22.05,76),(23.3,77),(24.55,76),(25.05,72),(26.05,69),(27.3,74)]:tones(y,st,m,5,.154,False,.24*np.cos(st*3))
for t0,d in [(5,3.8),(15.3,3.5),(19.3,2.6),(23.3,1.75)]:
 t=ts(d);put(y,t0-d,(.051*noise(d,1200,210)+.115*noise(d,145,48))*np.power(t/d,3))
y=reverb(y)
t=ts(5)
hit=.25*noise(5,145,25)*np.exp(-1.28*t)+.17*noise(5,5600,600)*np.exp(-18*t)+.47*np.sin(2*np.pi*(44*t-2*np.exp(-t*16)))*np.exp(-1.88*t)+.10*noise(5,920,200)*np.exp(-4*t)
for tm,v in [(7,1.5),(7.47,.33),(8.07,.15),(15.3,.52),(19.3,.7),(23.3,.78)]:put(y,tm,v*hit)
t=ts(12);fx=bed(12)*.37;put(fx,7,hit*1.2);put(fx,7.47,hit*.26);put(fx,8.07,hit*.12)
xs=np.max(abs(fx[:,0]).reshape(400,-1),axis=1)**.68;xs/=xs.max()
xs.astype('float32').tofile('/tmp/peaks.bin')
open('dist/peaks.json','w').write(str(xs.round(4).tolist()))
save(fx,'fx')
save(y,'film')
y=bed(36)
for j,st in enumerate([0,8,16,24]):
 for k,m in enumerate(chords[j]):tones(y,st+.21*k,m,11,.065,True,np.sin(k*3.+j*2)*.5)
 for k,m in enumerate([[74,81,76,77],[77,76,72,69],[74,81,76,77],[79,76,72,69]][j]):tones(y,st+[.56,2.8,3.8,5.33][k],m,7,.1,False,.5*np.cos(k*4))
save(reverb(y),'theme')
