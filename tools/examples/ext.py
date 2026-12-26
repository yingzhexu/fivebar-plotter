import numpy as np
from PIL import Image,ImageDraw,ImageFilter
im=Image.open('g.jpg').convert('RGB');print(im.size,dict(im.getexif()))
g=im.convert('L');G=np.asarray(g.filter(ImageFilter.GaussianBlur(2)),float);B=np.asarray(g.filter(ImageFilter.MaxFilter(61)).filter(ImageFilter.GaussianBlur(25)),float);dark=G<.55*B
C={(-40,90):(228,1205),(-40,10):(1005,1675),(40,10):(1010,95),(40,90):(280,390),(0,10):(1175,795),(0,90):(367,790),(-40,50):(730,1430),(40,50):(783,283),(0,50):(866,793)}
W={0:[(1005,1675),(1090,1430),(1165,1080),(1175,795),(1140,450),(1085,230),(1010,95)],           # y=10: x -40→40
 1:[(730,1430),(800,1260),(850,1040),(866,793),(845,500),(783,283)],
 2:[(228,1205),(325,1040),(355,900),(367,790),(360,640),(325,520),(280,390)],
 3:[(1010,95),(910,190),(783,283),(600,350),(380,405),(280,390)],                                    # x=40: y 10→90
 4:[(1175,795),(866,793),(620,790),(367,790)],
 5:[(1005,1675),(880,1530),(730,1430),(550,1330),(400,1280),(228,1205)]}
obs={}
for i,w in W.items():
    w=np.array(w,float);P=[]
    for a,b in zip(w[:-1],w[1:]):
        L=np.hypot(*(b-a));n=np.array([-(b-a)[1],(b-a)[0]])/L
        for t in np.arange(22/L,1-22/L,25/L):
            c=a+(b-a)*t;k=np.arange(-45,46);q=(c+k[:,None]*n).round().astype(int);d=dark[q[:,1].clip(0,1999),q[:,0].clip(0,1499)]
            if not d.any(): continue
            j=np.where(d)[0];j0=j[abs(k[j]).argmin()];lo=hi=j0
            while lo>0 and d[lo-1]: lo-=1
            while hi<90 and d[hi+1]: hi+=1
            if 8<hi-lo<48: P.append(c+n*(k[lo]+k[hi])/2)
    obs[i]=np.array([w[0]]+P+[w[-1]])
np.save('obs.npy',obs,allow_pickle=True)
D=ImageDraw.Draw(im)
for i,P in obs.items():
    D.line([tuple(p) for p in P],fill=['red','lime','cyan','yellow','magenta','orange'][i],width=4)
im.resize((900,1200)).save('ext.png')
