# 从笔画数据取中线，压成 hz.bin.gz。只当数据读，不执行里面的东西
import tarfile,json,gzip,struct,math,sys
src,out=sys.argv[1:3]
def rdp(p,e):
    if len(p)<3: return p
    (ax,ay),(bx,by)=p[0],p[-1];dx,dy=bx-ax,by-ay;q=dx*dx+dy*dy;m=e;k=0
    for i in range(1,len(p)-1):
        t=max(0,min(1,((p[i][0]-ax)*dx+(p[i][1]-ay)*dy)/q)) if q else 0
        d=math.hypot(p[i][0]-ax-t*dx,p[i][1]-ay-t*dy)
        if d>m:m=d;k=i
    return rdp(p[:k+1],e)[:-1]+rdp(p[k:],e) if k else [p[0],p[-1]]
r={};lic=None
with tarfile.open(src) as t:
    for m in t:
        if not m.isfile(): continue
        n=m.name.split('/')[-1]
        if n.upper().startswith('ARPHICPL'): lic=t.extractfile(m).read()
        if not n.endswith('.json') or len(n)!=6 or ord(n[0])<0x2e80 or ord(n[0])>0xffff: continue
        r[ord(n[0])]=json.loads(t.extractfile(m).read())['medians']
cs=[];A=bytearray();B=bytearray();X=bytearray();Y=bytearray();np=0;px=py=0
c8=lambda v:max(0,min(255,round(v/4)))
for c in sorted(r):
    s=[rdp([(x,900-y) for x,y in l],7) for l in r[c]]
    cs.append(c);A.append(len(s))
    for l in s:
        assert 2<=len(l)<256;B.append(len(l));np+=len(l)
        for x,y in l:
            x=c8(x);y=c8(y);X.append((x-px)&255);Y.append((y-py)&255);px,py=x,y
b=struct.pack('<III',len(cs),len(B),len(X))+struct.pack('<%dH'%len(cs),*cs)+A+B+X+Y
z=gzip.compress(bytes(b),9,mtime=0);open(out,'wb').write(z)
if lic: open('ARPHICPL.TXT','wb').write(lic)
print(len(r),'字',np,'点',len(b),'->',len(z),'许可',bool(lic));print('缺：',[c for c in '你好中国我爱写字春风福龙的一是了' if ord(c) not in r])
