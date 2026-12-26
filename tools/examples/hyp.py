from fit import *
import sys,itertools
from concurrent.futures import ProcessPoolExecutor
obs=np.load('obs.npy',allow_pickle=True).item();CFG=[(1565,10.78,0.),(1349,-11.01,0.)];pd=12.
A,sg,I=path(pd);US=np.array([CFG[i][0]+(A[i]-MID)*CFG[i][1] for i in(0,1)])
OB=[(i,(P-[750,1000])/1000) for i,P in obs.items()]
def phys(q,swap,sgn):          # q: a1500_L,k_L,sl_L,a1500_R,k_R,sl_R
    out=[]
    for j in(0,1):
        ch=1-j if swap else j;m,k,b=q[3*j:3*j+3]
        # 间隙方向按物理转动方向
        out.append(m+sgn[j]*(US[ch]-1500)/k-sgn[j]*np.sign(CFG[ch][1])*sg[ch]*b/2)
    return np.array(out)
def res(q,swap,sgn,raw=False,persp=True):
    a=phys(q,swap,sgn);Z=np.array(fk(a,pd));c,s=np.cos(q[6]),np.sin(q[6]);X=np.stack([Z[0],Z[1]-122],1)
    W=np.stack([c*X[:,0]-s*X[:,1],s*X[:,0]+c*X[:,1]],1)*q[7]/100+q[8:10]     # 1000px 单位
    W=W/(1+W@q[10:12])[:,None];r=[]
    mm=80.
    for i,P in OB:
        Q=W[I==i];r.append(seg(P,Q).ravel()*mm)
        for E_ in(P[0],P[-1]): r.append(.7*mm*min((E_-Q[0],E_-Q[-1]),key=lambda v:v@v))
        # 防止整条线缩成一段：端点也要对上
        for E_ in(Q[0],Q[-1]): r.append(.7*mm*min((E_-P[0],E_-P[-1]),key=lambda v:v@v))
    r=np.concatenate(r)
    if raw: return r
    r=r/.7;r=r/np.sqrt(np.sqrt(1+(r/3)**2))
    return np.concatenate([r,[(q[1]-10.7)/.5,(q[4]-10.7)/.5,(q[2]-2)/2,(q[5]-2)/2,q[10]/.12,q[11]/.12,(np.log(abs(q[7])+1e-9)-np.log(1.25))/.5]])
def lm(q,*a,n=60):
    lam=1e-2;r=res(q,*a);f=r@r;N=len(q)
    if not np.isfinite(f): return 1e18,q
    for _ in range(n):
        J=np.stack([(res(q+1e-5*np.eye(N)[j],*a)-r)/1e-5 for j in range(N)],1);H=J.T@J;g=J.T@r
        if not np.isfinite(H).all(): break
        for _ in range(12):
            d=-np.linalg.solve(H+lam*np.diag(np.diag(H)+1e-9),g);n_=res(q+d,*a);fn=n_@n_
            if np.isfinite(fn) and fn<f: break
            lam*=5
        else: break
        done=f-fn<1e-6*f;q,r,f=q+d,n_,fn;lam=max(lam/8,1e-9)
        if done: break
    return f,q
def job(a):
    swap,s0,s1=a;best=(1e18,None)
    for mL in(35,60,85):
        for mR in(35,60,85):
            for th in(0,np.pi/2,np.pi,-np.pi/2):
                q=np.array([mL,10.7,1,mR,10.7,1,th,1.2,0,-.1,0,0.]);f,q=lm(q,swap,(s0,s1),n=12)
                if f<best[0]: best=(f,q)
    if best[1] is None: return a,1e18,None,0
    f,q=lm(best[1],swap,(s0,s1));return a,f,q,np.sqrt((res(q,swap,(s0,s1),True)**2).mean())
if __name__=='__main__':
    H=list(itertools.product((0,1),(1,-1),(1,-1)))
    with ProcessPoolExecutor(4) as ex:
        for a,f,q,r in sorted(ex.map(job,H),key=lambda t:t[1]): print('对调' if a[0] else '不对调','方向',a[1:],'代价 %.0f 残差 %.2f mm'%(f,r),None if q is None else np.round(q,3).tolist())
