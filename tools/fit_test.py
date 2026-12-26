from fit import *
rng=np.random.default_rng(3);cfg=[(1565,10.78,0.),(1349,-11.01,0.)];pd=12.
A,sg,I=path(pd);G=np.array(fk(A,pd));print('fk/ik 往返误差',abs(np.array(ik(*G,pd))-A).max())
for n in range(8):
    t=np.array([1565+rng.normal(0,60),10.78+rng.normal(0,.6),rng.uniform(.5,4),1349+rng.normal(0,60),-11.01+rng.normal(0,.6),rng.uniform(.5,4)])
    Z=sim(t,cfg,A,sg,pd).T;th=rng.normal(0,.15);M=np.array([[np.cos(th),-np.sin(th)],[np.sin(th),np.cos(th)]])
    W=(Z-[0,122])@M.T+rng.normal(0,30,2);obs=[]
    for i in range(6):
        Q=W[I==i];k=np.linspace(0,len(Q)-1,9).astype(int);obs.append((i,Q[k]+rng.normal(0,.4,(9,2))))
    p,rms,_=fit(obs,cfg,pd);new=[tuple(p[:3]),tuple(p[3:])]
    print('修前 平均%.1f 最大%.1f mm → 修后 平均%.2f 最大%.2f | 拟合残差 %.2f | 参数误差'%(*err(cfg,t,pd),*err(new,t,pd),rms),np.round(p-t,2))
