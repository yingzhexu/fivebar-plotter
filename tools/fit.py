import numpy as np
S,D,R=72.,75.,125.;MID=60.
LINES=[[(-40,10),(40,10)],[(40,50),(-40,50)],[(-40,90),(40,90)],[(40,90),(40,10)],[(0,10),(0,90)],[(-40,90),(-40,10)]]
CIRC=[(-20+4*np.cos(a),30+4*np.sin(a)) for a in np.linspace(0,2*np.pi,25)]
def order(s):   # 同网页 order()
    at=np.array([0,50.]);left=[(i,np.array(l,float)) for i,l in enumerate(s)];r=[]
    while left:
        c=[(np.hypot(*(at-l[e])),n,e) for n,(i,l) in enumerate(left) for e in(0,-1)]
        m,n,e=min(c,key=lambda t:t[0]);i,l=left.pop(n);l=l[::-1] if e else l;r.append((i,l));at=l[-1]
    return r
def elbow(s,a): return s*(S/2+D*np.sin(a)),D*np.cos(a)
def off(aL,ex,eu,pd):
    cx,cu=elbow(-1,aL);dx=ex-cx;dy=cu-eu;n=np.hypot(dx,dy);o=(10-pd)*.70710678
    return -o*dy/n,-o*dx/n
def ik(x,u,pd):
    ex,eu=x,u
    for _ in range(7):
        a=[]
        for s in(-1,1):
            dx=s*(ex-s*S/2);q=dx*dx+eu*eu;a.append(np.arctan2(dx,eu)+np.arccos((D*D+q-R*R)/(2*D*np.sqrt(q))))
        ox,ou=off(a[0],ex,eu,pd);ex,eu=x-ox,u-ou
    return np.degrees(a)
def fk(a,pd):
    a=np.radians(a);cx,cu=elbow(-1,a[0]);dx,du=elbow(1,a[1]);vx=dx-cx;vu=du-cu;h=np.hypot(vx,vu)
    t=np.sqrt(np.maximum(R*R-h*h/4,1))/h;ex=(cx+dx)/2-vu*t;eu=(cu+du)/2+vx*t;ox,ou=off(a[0],ex,eu,pd);return ex+ox,eu+ou
def path(pd):
    X=[];I=[];last=(0,50.)
    for i,l in order(LINES+[CIRC]):
        for a,b in [(last,l[0])]+list(zip(l[:-1],l[1:])):
            n=max(2,int(np.hypot(b[0]-a[0],b[1]-a[1])));t=np.linspace(0,1,n+1)[1:]
            X+=[(a[0]+(b[0]-a[0])*k,72+a[1]+(b[1]-a[1])*k) for k in t];I+=[-1 if a is last else i]*n
        last=tuple(l[-1])
    X=np.array(X);A=ik(X[:,0],X[:,1],pd);sg=np.zeros_like(A);cur=np.zeros(2)
    for j in range(A.shape[1]):
        if j:
            d=A[:,j]-A[:,j-1];cur=np.where(abs(d)>.004,np.sign(d),cur)
        sg[:,j]=cur
    return A,sg,np.array(I)
def sim(p,cfg,A,sg,pd):     # p = 真实 cL kL sL cR kR sR
    out=[]
    for i in(0,1):
        c,k,s=cfg[i];us=c+(A[i]+sg[i]*s/2-MID)*k;tc,tk,ts=p[3*i:3*i+3]
        out.append(MID+(us-tc)/tk-sg[i]*ts/2)
    return np.array(fk(np.array(out),pd))
def seg(P,Q):               # 点到折线的最近点
    a=Q[:-1];d=Q[1:]-a;L=np.maximum((d*d).sum(1),1e-9)
    t=np.clip(((P[:,None]-a)*d).sum(2)/L,0,1);C=a+t[...,None]*d;e=P[:,None]-C;m=(e*e).sum(2).argmin(1);return e[range(len(P)),m]
def fit(obs,cfg,pd,noise=.4):
    """obs: 每条线一个 (编号, Nx2 纸面毫米)，第一点和最后一点是线的端点；纸面坐标 x 右、y 朝前（向下）"""
    A,sg,I=path(pd);p0=np.array([v for c in cfg for v in c],float);sc=np.array([100,1,1,100,1,1,1,1,1.])
    def res(q,rob=True):
        p=p0+q[:6]*sc[:6];Z=sim(p,cfg,A,sg,pd);c,s=np.cos(q[6]),np.sin(q[6]);T=np.array(q[7:9])*100
        W=np.stack([c*Z[0]-s*(Z[1]-122)+T[0],s*Z[0]+c*(Z[1]-122)+T[1]],1);r=[]
        for i,P in obs:
            Q=W[I==i];e=seg(P,Q);r.append(e.ravel());ends=[Q[0],Q[-1]]
            for E in(P[0],P[-1]): r.append(.5*min((E-Z_ for Z_ in ends),key=lambda v:v@v))
        r=np.concatenate(r)/noise
        if rob: r=r/np.sqrt(np.sqrt(1+(r/2.5)**2))
        pr=np.array([q[0]/2,q[1]/1.,(p[2]-1)/2,q[3]/2,q[4]/1.,(p[5]-1)/2])
        return np.concatenate([r,pr])
    allp=np.concatenate([P for _,P in obs]);best=None
    for rot in(0,.25,-.25):
        q=np.zeros(9);q[6]=rot;q[7:9]=allp.mean(0)/100;lam=1e-2;r=res(q);f=r@r
        for _ in range(60):
            J=np.stack([(res(q+1e-5*np.eye(9)[j])-r)/1e-5 for j in range(9)],1);H=J.T@J;g=J.T@r
            dq=-np.linalg.solve(H+lam*np.diag(np.diag(H)+1e-6),g);n=res(q+dq);fn=n@n
            if np.isfinite(fn) and fn<f:
                done=f-fn<1e-7*f;q,r,f=q+dq,n,fn;lam=max(lam/5,1e-9)
                if done: break
            else:
                lam*=5
                if lam>1e9: break
        if best is None or f<best[0]: best=(f,q)
    p=p0+best[1][:6]*sc[:6];raw=res(best[1],False)[:-6]*noise
    return p,float(np.sqrt((raw**2).mean())),best[1]
def err(cfg,p,pd):          # 用 cfg 画网格时，去掉整体平移旋转后的误差
    A,sg,I=path(pd);Z=sim(p,cfg,A,sg,pd).T[I>=0];G=np.array(fk(A,pd)).T[I>=0];a=Z-Z.mean(0);b=G-G.mean(0)
    U,_,V=np.linalg.svd(a.T@b);M=U@np.diag([1,np.linalg.det(U@V)])@V;e=np.hypot(*(a@M-b).T);return e.mean(),e.max()
