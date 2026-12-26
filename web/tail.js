/* ---------- 画面 ---------- */
const cv=$("#cv"),cx=cv.getContext("2d");let K=1,OX=0,OY=0,bad=[],badKey="",offReach=0;
const wide=matchMedia("(min-width:900px)");
// 这个点两个舵机转不转得到（脉宽 500～2500）
function reach(x,u){if(!S)return true;for(let i=0;i<2;i++){const s=i?1:-1,dx=s*x-SPAN/2,q=dx*dx+u*u,c=(L1*L1+q-L2*L2)/(2*L1*Math.sqrt(q));if(Math.abs(c)>1)return false;const a=(Math.atan2(dx,u)+Math.acos(c))/D2R,p=S.cfg.center[i]+(a-60)*S.cfg.k[i];if(p<500||p>2500)return false}return true}
function zones(){const k=S?S.cfg.center+"|"+S.cfg.k:"";if(k==badKey)return;badKey=k;bad=[];for(let i=0;i<50;i++)for(let j=0;j<50;j++)if(!reach(-AX+i*2+1,U0+j*2+1))bad.push([i,j]);check()}
function check(){offReach=0;if(!bad.length)return;const z=new Set(bad.map(([i,j])=>j*50+i));for(const l of out)for(let i=1;i<l.length;i++){const a=l[i-1],b=l[i],n=Math.ceil(dist(a,b)/2)||1;for(let t=0;t<=n;t++){const x=a[0]+(b[0]-a[0])*t/n,y=a[1]+(b[1]-a[1])*t/n;if(z.has(Math.min(49,y/2|0)*50+Math.min(49,(x+AX)/2|0))){offReach++;break}}}}
function paint(){
  const W=cv.clientWidth,big=wide.matches,H=big?cv.clientHeight:Math.round(Math.min(W*.97,innerHeight*.6)),r=devicePixelRatio||1;if(!W||!H)return;
  if(!big)cv.style.height=H+"px";else cv.style.height="";
  if(cv.width!=Math.round(W*r)||cv.height!=Math.round(H*r)){cv.width=Math.round(W*r);cv.height=Math.round(H*r)}
  const st=getComputedStyle(document.documentElement),css=n=>st.getPropertyValue(n).trim();
  K=big?Math.min(W/212,H/200):Math.min(W/116,H/112.5);OX=W/2;OY=big?Math.max(0,(H-200*K)/2)+14*K:H-7*K-(U0+SZ)*K;
  cx.setTransform(r,0,0,r,0,0);cx.fillStyle=css("--mat");cx.fillRect(0,0,W,H);
  const X=x=>OX+x*K,Y=u=>OY+u*K,P0=Y(U0),PL=X(-AX),PS=SZ*K;cx.lineJoin=cx.lineCap="round";
  // 切割垫的格线
  cx.lineWidth=1;for(const[m,c]of[[10,"--mat2"],[50,"--matline"]]){cx.strokeStyle=css(c);cx.beginPath();for(let x=Math.ceil(-OX/K/m)*m;X(x)<W;x+=m){const p=Math.round(X(x))+.5;cx.moveTo(p,0);cx.lineTo(p,H)}for(let u=Math.ceil((-OY/K-U0)/m)*m;Y(U0+u)<H;u+=m){const p=Math.round(Y(U0+u))+.5;cx.moveTo(0,p);cx.lineTo(W,p)}cx.stroke()}
  // 纸
  cx.fillStyle="#0003";cx.fillRect(PL+2,P0+4,PS,PS);cx.fillStyle=css("--paper");cx.fillRect(PL,P0,PS,PS);
  cx.fillStyle="#c8321f1c";for(const[i,j]of bad){const a=Math.round(PL+i*2*K),b=Math.round(P0+j*2*K);cx.fillRect(a,b,Math.round(PL+(i+1)*2*K)-a,Math.round(P0+(j+1)*2*K)-b)}
  cx.strokeStyle="#0000000d";cx.beginPath();for(let i=10;i<100;i+=10){cx.moveTo(PL+i*K,P0);cx.lineTo(PL+i*K,P0+PS);cx.moveTo(PL,P0+i*K);cx.lineTo(PL+PS,P0+i*K)}cx.stroke();
  cx.fillStyle=css("--matink");cx.font="12px system-ui,sans-serif";cx.textBaseline="middle";cx.textAlign="center";
  if(big){for(let i=0;i<=100;i+=20){cx.fillText(i,PL+i*K,P0+PS+14);cx.textAlign="right";cx.fillText(i,PL-9,P0+i*K);cx.textAlign="center"}}
  const line=(l,c,w)=>{cx.strokeStyle=c;cx.lineWidth=w;cx.beginPath();l.forEach((p,i)=>i?cx.lineTo(X(p[0]),Y(p[1]+U0)):cx.moveTo(X(p[0]),Y(p[1]+U0)));cx.stroke()};
  const run=S&&(S.st=="job"||S.st=="paused")&&S.total>0,pen=css("--pen"),lw=Math.max(1.8,.6*K);let left=run?S.done:0;
  for(const l of out){line(l,run?css("--ghost"):pen,lw);
    if(run&&left>0){const d=[l[0]];for(let i=1;i<l.length&&left>0;i++){const s=dist(l[i-1],l[i]),t=Math.min(1,left/(s||1));d.push([l[i-1][0]+(l[i][0]-l[i-1][0])*t,l[i-1][1]+(l[i][1]-l[i-1][1])*t]);left-=s}line(d,pen,lw+.4)}}
  if(live)line(live,pen,lw);
  if(!out.length&&!live){cx.fillStyle="#7a8783";cx.font="15px system-ui,sans-serif";cx.fillText(tab=="draw"&&src=="hand"?"在这里画":"空白画纸",X(0),P0+PS*.76)}
  // 机器
  const on=S&&S.st!="off",a=on?S.a:[47.3,47.3],el=i=>{const s=i?1:-1;return[s*(SPAN/2+L1*Math.sin(a[i]*D2R)),L1*Math.cos(a[i]*D2R)]},A=el(0),B=el(1);
  const bar=(p,w,al)=>{cx.globalAlpha=al;for(const[c,d]of[["#28433c",w*K+2.5],["#f4f6f5",w*K]]){cx.strokeStyle=c;cx.lineWidth=d;cx.beginPath();cx.moveTo(X(p[0][0]),Y(p[0][1]));cx.lineTo(X(p[1][0]),Y(p[1][1]));cx.stroke()}};
  const dot=(p,R,c)=>{cx.fillStyle=c;cx.beginPath();cx.arc(X(p[0]),Y(p[1]),R,0,7);cx.fill()},al=live?.2:out.length?(big?.5:.3):on?.9:.45;
  const vx=B[0]-A[0],vu=B[1]-A[1],h=Math.hypot(vx,vu),q=L2*L2-h*h/4;
  if(q>0){const t=Math.sqrt(q)/h,E=[(A[0]+B[0])/2-vu*t,(A[1]+B[1])/2+vx*t];bar([A,E],6,al);bar([B,E],6,al);dot(E,9*K*.8,"#28433c");dot(E,9*K*.8-1.4,"#f4f6f5");dot(E,(on&&S.cam<(S.cfg.camUp+S.cfg.camDown)/2?3.4:4.6)*K*.8,on&&S.cam<(S.cfg.camUp+S.cfg.camDown)/2?css("--red"):"#1b2321")}
  bar([[-36,0],A],8,al);bar([[36,0],B],8,al);dot(A,2*K,"#1b2321");dot(B,2*K,"#1b2321");
  cx.globalAlpha=1;if(big){const box=(x,u,w,d,c,R)=>{cx.fillStyle=c;cx.beginPath();cx.roundRect?cx.roundRect(X(x),Y(u),w*K,d*K,R*K):cx.rect(X(x),Y(u),w*K,d*K);cx.fill()};box(-52,-94,104,112,"#0003",9);box(-53,-96,106,112,"#f4f6f5",9);box(-50,-93,100,106,"#e6ebe9",7);
    cx.fillStyle="#5b6e68";cx.font=`${Math.max(12,5*K)}px system-ui,sans-serif`;cx.fillText("机器",X(0),Y(2))}
}
const NAME={off:"舵机没启用",starting:"舵机启动中…",idle:"准备好了",job:"正在画",paused:"已暂停，笔已抬起",move:"移动中…",servo:"校准模式"};
function show(){
  zones();
  const st=S?S.st:"",sEl=$("#status");sEl.textContent=S?(S.pausing?"正在暂停…":S.ending?"正在归位…":NAME[st])+(BT?" · 蓝牙":" · Wi-Fi"):BT?(linking?"正在连接蓝牙…":"蓝牙没连接"):"没有连上写字机";const mute=S&&okAt&&Date.now()-okAt>4500;if(mute)sEl.textContent="写字机没有回应…";sEl.dataset.c=!S||mute?"bad":st=="idle"?"ok":st=="off"?"":"run";
  $("#bLink").hidden=!BT||!!S;$("#bLink").disabled=linking;$("#bLink").textContent=linking?"正在连接…":"连接蓝牙";$("#bEnable").hidden=BT&&!S||!!S&&st!="off";$("#bEnable").disabled=!S;$("#bStart").hidden=!["idle","starting","move","servo"].includes(st);$("#bStart").disabled=st!="idle"||!out.length||busy;
  $("#bPause").hidden=st!="job"||!!S.ending;$("#bPause").disabled=!!(S&&S.pausing);$("#bResume").hidden=st!="paused";$("#bStop").hidden=!(st=="job"&&!S.ending||st=="paused");
  const run=S&&(st=="job"||st=="paused")&&S.total>0,n=out.reduce((a,l)=>a+l.length,0),sp=S?S.cfg.speed:25;
  $("#bar").hidden=!run;$("#bar i").style.width=run?Math.min(100,S.done/S.total*100)+"%":"0";
  const min=(outLen/sp*1.25+out.length*2)/60;
  if(!busy)$("#info").textContent=run?`画了 ${Math.round(S.done/S.total*100)}%`:!S?(BT?"写字机通电后，点“连接蓝牙”":"连上写字机的 Wi-Fi 后会自动恢复"):out.length?`${out.length} 笔，${min<1?"不到 1":"约 "+Math.round(min)} 分钟`:"画纸还是空的";
  const low=S&&S.cfg.camUp-S.cfg.camDown<20&&out.length>1;const w=tuning?"":low?`写字抬笔只比落笔高 ${S.cfg.camUp-S.cfg.camDown}°，笔画之间会拖线。到“校准 → 只校准凸轮”把写字抬笔再抬高一点。`:n>MAXP?"线条太多，请缩小或换简单的图。":offReach?"有线条进了红色角落，舵机转不到，会画歪。请挪开或缩小。":cut?"超出画纸的部分会被裁掉。":"";$("#warn").hidden=!w||!!run;$("#warn").textContent=w;
  const t=reboot?"写字机刚才断电重启了，多半是供电不足。换成 5V 2A 以上的充电头，不要用电脑的 USB 口。":weak?"启动舵机时没收到回应，正在重试…":S&&S.note||"";$("#note").hidden=!t;$("#note").textContent=t;
  if(S){
    let no=0;$$('[data-p=move] button').forEach(b=>{let ok=true;if(b.dataset.go){const[x,u]=b.dataset.go.split(",");ok=reach(+x,+u);if(!ok)no++}b.disabled=st!="idle"||!ok});$("#goHint").textContent=no?"灰色的角落舵机转不到。":"";
    $$("#jog button,#c0,#c90").forEach(b=>b.disabled=st!="servo"||!!S.solo);$("#calDone").disabled=st!="servo"||!!S.solo;$("#camGo").hidden=!!S.solo;$("#camGo").disabled=!["off","idle"].includes(st);$("#camBox").hidden=!S.solo;$$("#camBox button").forEach(b=>b.disabled=st!="servo");$("#camNow").textContent=st=="servo"?`${Math.round(S.a[2])}°`:"—";$("#camTip").textContent=S.solo?`现在：写字落笔 ${S.cfg.camDown}°${S.solo&2?" ✓":""}，写字抬笔 ${S.cfg.camUp}°${S.solo&4?" ✓":""}，彻底抬笔 ${S.cfg.camTop}°${S.solo&8?" ✓":""}`:"";$("#asm").disabled=st!="off";$("#reset").disabled=st!="off";
    $("#now").textContent=st=="servo"&&!S.solo?`${Math.round(S.a[wi])}°`:"—";
    for(const g of SET)for(const[k]of g[1]){const e=$("#s_"+k);if(e&&document.activeElement!=e)e.value=S.cfg[k]}}
  else $$('[data-p=move] button,[data-p=cal] .btn:not(#grid),#reset').forEach(b=>b.disabled=true);
  const lock=run||busy;$$("[data-p=draw] button,[data-p=draw] input").forEach(b=>{if(b.id!="addImg")b.disabled=lock});$("#addImg").disabled=lock||!raw;$("#grid").disabled=lock;$("#clear").disabled=lock||!items.length;$("#undo").disabled=lock||!(items.length||wiped);
  document.body.classList.toggle("only",(tab=="cal"||tab=="set")&&!run);
  const dr=tab=="draw"&&!lock;cv.className=dr&&src=="hand"?"draw":dr&&items.length?"drag":"";
  tuneFix();tuneUI();cals();paint();
}
function syncAdj(){const it=items[items.length-1];$("#adj").hidden=!it;if(!it)return;$("#aS").value=it.s;$("#aX").value=it.x;$("#aY").value=it.y;$("#aR").value=it.r;adjText(it)}
function adjText(it){$("#oS").textContent=Math.round(it.s)+"%";$("#oX").textContent=Math.round(it.x)+" mm";$("#oY").textContent=Math.round(it.y)+" mm";$("#oR").textContent=it.r+"°"}

/* ---------- 校准记录 ---------- */
let calKey="",calBusy=false;
async function cals(){ // 校准变了，或刚打开校准页时才读
  const k=S?tab+S.cfg.center+S.cfg.k+S.cfg.slackL+S.cfg.slackR+S.st:"";if(tab!="cal"||!S||calBusy||k==calKey)return;calBusy=true;
  try{const l=await get("cals");calKey=k;const box=$("#cals");box.textContent="";
    l.forEach((c,i)=>{const d=document.createElement("div");d.className="cal";const s=document.createElement("span");s.textContent=c.t?new Date(c.t*1e3).toLocaleString("zh-CN",{month:"long",day:"numeric",hour:"2-digit",minute:"2-digit"}):"以前做好的校准";d.append(s);
      if(c.now){const b=document.createElement("b");b.textContent="正在用";d.append(b)}
      else{const b=document.createElement("button");b.className="btn";b.textContent="恢复";b.disabled=!["off","idle"].includes(S.st);b.onclick=()=>ask("恢复这份校准？",S.st=="idle"?"手臂会马上动到新的中间位置，手先离开。":"舵机不会动，下次启用时生效。","恢复",()=>cmd("recal",{i}));d.append(b)}box.append(d)});
    if(!l.length)box.innerHTML='<p class="hint">还没有记录。校准完成后会自动出现在这里。</p>'}catch(e){}calBusy=false}

/* ---------- 操作 ---------- */
$("#bLink").onclick=btOpen;
let yes=null,back=null;function ask(t,p,y,f){back=document.activeElement;$("#askT").textContent=t;$("#askP").textContent=p;$("#askY").textContent=y;yes=f;$("#ask").hidden=false;$("#askN").focus()}
const shut=()=>{$("#ask").hidden=true;yes=null;if(back)back.focus()};
$("#askN").onclick=shut;$("#askY").onclick=()=>{const f=yes;shut();f&&f()};$("#ask").onclick=e=>{if(e.target.id=="ask")shut()};
$("#ask").onkeydown=e=>{if(e.key=="Escape")shut();if(e.key=="Tab"){e.preventDefault();(document.activeElement.id=="askN"?$("#askY"):$("#askN")).focus()}};
let rq=0;const later=()=>{cancelAnimationFrame(rq);rq=requestAnimationFrame(rebuild)};
for(const[id,k]of[["aS","s"],["aX","x"],["aY","y"],["aR","r"]])$("#"+id).oninput=e=>{const it=items[items.length-1];if(!it)return;it[k]=+e.target.value;adjText(it);later()};
const canEdit=()=>!busy&&!(S&&(S.st=="job"||S.st=="paused"));
const pos=e=>{const r=cv.getBoundingClientRect();return[(e.clientX-r.left-OX)/K,(e.clientY-r.top-OY)/K-U0]},cl=(v,a,b)=>Math.max(a,Math.min(b,v)),at=e=>{const p=pos(e);return[cl(p[0],-AX,AX),cl(p[1],0,SZ)]};
let grab=null;
cv.onpointerdown=e=>{if(tab!="draw"||!canEdit()||!e.isPrimary)return;const p=pos(e);if(p[0]<-AX-3||p[0]>AX+3||p[1]<-3||p[1]>SZ+3)return;
  if(src=="hand"){cv.setPointerCapture(e.pointerId);live=[at(e)];return}
  const it=items[items.length-1];if(it){cv.setPointerCapture(e.pointerId);grab=[p[0]-it.x,p[1]-it.y]}};
cv.onpointermove=e=>{if(!e.isPrimary)return;
  if(grab){const it=items[items.length-1],p=pos(e);it.x=cl(p[0]-grab[0],-AX,AX);it.y=cl(p[1]-grab[1],0,SZ);syncAdj();later();return}
  if(!live)return;const ev=e.getCoalescedEvents?e.getCoalescedEvents():[];for(const q of ev.length?ev:[e]){const p=at(q);if(dist(p,live[live.length-1])>.25)live.push(p)}paint()};
cv.onpointerup=cv.onpointercancel=()=>{grab=null;if(!live)return;const l=live;live=null;if(l.length==1)l.push([l[0][0]+(l[0][0]>49?-.3:.3),l[0][1]]);let a=0,b=0;for(const p of l){a+=p[0]/l.length;b+=p[1]/l.length}items.push({p:[l.map(p=>[p[0]-a,p[1]-b])],x:a,y:b,s:100,r:0});syncAdj();rebuild()};
let wiped=null;$("#undo").onclick=()=>{if(items.length)items.pop();else if(wiped)items=wiped;wiped=null;syncAdj();rebuild()};$("#clear").onclick=()=>{wiped=items;items=[];syncAdj();rebuild();toast("已清空，点“撤销”可以找回来")};
// 汉字笔画：第一次用时才读
let HZ=null,hzJob=null;
function hzOpen(b){const v=new DataView(b),n=v.getUint32(0,true),m=v.getUint32(4,true),q=v.getUint32(8,true),u=new Uint8Array(b);let a=12+n*2,c=a+n,x=c+m,y=x+q,X=0,Y=0;const r=new Map;
  for(let i=0;i<n;i++){const s=[];for(let k=u[a+i];k--;){const l=[];for(let j=u[c++];j--;){X=X+u[x++]&255;Y=Y+u[y++]&255;l.push([X/256,Y/256])}s.push(l)}r.set(v.getUint16(12+i*2,true),s)}return r}
const hzLoad=()=>hzJob||(hzJob=(async()=>{const e=$("#hzd");let b;
  if(e){const t=atob(e.textContent),z=new Uint8Array(t.length);for(let i=0;i<t.length;i++)z[i]=t.charCodeAt(i);b=await new Response(new Blob([z]).stream().pipeThrough(new DecompressionStream("gzip"))).arrayBuffer()}
  else{const r=await fetch("/hz.bin?v=1");if(!r.ok)throw 0;b=await r.arrayBuffer()}
  return HZ=hzOpen(b)})().catch(e=>{hzJob=null;throw Error("笔画数据没读到，再点一次")}));
// 小弯磨圆，折和钩保持尖
function soft(l){for(let t=0;t<2&&l.length>2;t++){const r=[l[0]];for(let i=1;i<l.length-1;i++){const[a,b,c]=[l[i-1],l[i],l[i+1]],p=[b[0]-a[0],b[1]-a[1]],q=[c[0]-b[0],c[1]-b[1]],h=(p[0]*q[0]+p[1]*q[1])/(Math.hypot(...p)*Math.hypot(...q)||1);
  if(h<.6)r.push(b);else r.push([b[0]-p[0]/4,b[1]-p[1]/4],[b[0]+q[0]/4,b[1]+q[1]/4])}r.push(l[l.length-1]);l=r}return l}
function hzLines(t){const c=document.createElement("canvas").getContext("2d");c.font='100px "PingFang SC","Microsoft YaHei",sans-serif';const res=[];let y=0;
  for(const l of t.replace(/\s+$/,"").split("\n")){let x=0;for(const g of l){const s=HZ.get(g.codePointAt(0));
    if(s){for(const p of s)res.push(soft(p).map(q=>[x+q[0],y+q[1]]));x+=1.08;continue}
    const w=c.measureText(g).width/100;if(g.trim())for(const p of order(glyph(g)))res.push(p.map(q=>[x+q[0],y+q[1]]));x+=w+.04}y+=1.15}
  return res}
// 字母、数字、标点没有笔画数据，用细字体描
function glyph(g){const f=120,c=document.createElement("canvas");c.width=f*1.6;c.height=f*1.4;const x=c.getContext("2d",{willReadFrequently:true});x.font=`300 ${f}px "PingFang SC","Microsoft YaHei",sans-serif`;x.textBaseline="alphabetic";x.fillText(g,10,f);
  return trace(thin(bits(x,c.width,c.height,v=>v<128),c.width,c.height),c.width,c.height,f*.07).map(l=>l.map(p=>[(p[0]-10)/f,(p[1]-f*.12)/f]))}
$("#addText").onclick=async()=>{const t=$("#txt").value,f=$("#font").value;if(!t.trim())return;if(f!="hz")return addItem(textLines(t,f),80);
  const b=$("#addText");if(!HZ){b.textContent="正在读笔画…";b.disabled=true}
  try{await hzLoad();addItem(hzLines(t),85,1);const n=Math.max(...t.trimEnd().split("\n").map(l=>[...l].length),t.trimEnd().split("\n").length),mm=Math.round(85/(n*1.1));if(mm<20)toast(`每个字只有 ${mm} mm，容易糊。一次少写几个会清楚很多`)}catch(e){toast(e.message)}
  b.textContent="放到纸上";show()};
$$("#shapes button").forEach(b=>b.onclick=()=>addItem(SH[b.dataset.k](),b.dataset.k=="box"?50:80));
$("#grid").onclick=()=>{const f=()=>{items=[{p:GRID.map(l=>l.map(q=>[...q])),x:0,y:0,s:100,r:0}];syncAdj();rebuild();toast("网格放好了，点“开始画”");scrollTo(0,0)};items.length?ask("清空画纸？","放校准网格要先清掉纸上现在的图案。","清空并放网格",f):f()};
$("#fImg").onchange=async e=>{const f=e.target.files[0];if(!f)return;const i=new Image,u=URL.createObjectURL(f);try{i.src=u;await i.decode();raw=i;$("#pv").src=u;$("#pv").hidden=false;$("#pi").setAttribute("hidden","");$("#pn").textContent="换一张"}catch(_){raw=null;toast("打不开这张图片")}show()};
$("#addImg").onclick=()=>addItem(imgLines(),90);$("#th").oninput=e=>$("#oTh").textContent=e.target.value;$("#oTh").textContent=128;
$("#fSvg").onchange=async e=>{const f=e.target.files[0];if(!f)return;try{addItem(svgLines(await f.text()),90)}catch(x){toast(x.message)}e.target.value=""};
async function send(tip){ // 把纸上的线条发给写字机并开始画
  const n=out.reduce((a,l)=>a+l.length,0);await post("begin");let b="",c=0;
  for(const l of out){let i=0;for(const[x,y]of l){b+=`${i++?"L":"M"} ${Math.round(x*10)} ${Math.round((y+U0)*10)} `;if(b.length>2500){await post("add",null,b);b="";$("#info").textContent=tip||`正在发送 ${Math.round(c/n*100)}%`}c++}}
  if(b)await post("add",null,b);await post("start")}
$("#bStart").onclick=async()=>{
  if(out.reduce((a,l)=>a+l.length,0)>MAXP){toast("线条太多，请缩小或换简单的图");return}
  busy=true;show();try{await send()}catch(e){toast(e.message)}
  busy=false;poll();
};
/* ---------- 微调向导：画几种，挑最好的 ---------- */
const DIG=[,"M2 0L2 6","M0 0L4 0L4 3L0 3L0 6L4 6","M0 0L4 0L4 3L1 3M4 3L4 6L0 6","M0 0L0 3L4 3M4 0L4 6","M4 0L0 0L0 3L4 3L4 6L0 6","M4 0L0 0L0 6L4 6L4 3L0 3"];
const dig=(n,x,y)=>DIG[n].slice(1).split("M").map(p=>p.split("L").map(q=>{const[a,b]=q.split(" ");return[x+ +a,y+ +b]}));
const row=i=>{const y=22+i*16,r=dig(i+1,-44,y-3);r.push([[-32,y],[30,y]],curve(36,a=>[-32+a/(2*Math.PI)*62,y+6+2.5*Math.sin(a*3)]));return r};
const ring=i=>{const x=[-28,0,28][i%3],y=i<3?38:78;return[...dig(i+1,x-2,y-20),curve(48,a=>[x+10*Math.cos(a),y+10*Math.sin(a)]),[[x-5,y-5],[x+5,y-5],[x+5,y+5],[x-5,y+5],[x-5,y-5]]]};
const near=(v,d)=>+cl(v+d,0,5).toFixed(1);
const TUNE=[
  {t:"<b>第 1 步：速度</b>　画 5 行，每行一条直线、一条波浪线，速度不一样。约 2 分钟。",q:"哪一行<b>最平滑、最不抖</b>？",n:"speed",f:row,v:()=>[8,14,20,28,36].map(speed=>({speed})),l:o=>o.speed+" mm/s"},
  {t:"<b>第 2 步：齿轮间隙</b>　画 6 个圆，每个圆里有一个方块，补偿从小到大。约 2 分钟。",q:"哪个<b>圆最圆、接口对得最齐</b>？",f:ring,v:()=>[0,.8,1.6,2.4,3.2,4].map(a=>({slackL:a,slackR:a})),l:o=>"补偿 "+o.slackL},
  {t:"<b>第 3 步：左右臂分开细调</b>　在刚才选的附近再画 5 个。约 2 分钟。",q:"这次哪个最圆？<b>1 是刚才选的</b>，差不多就选 1。",f:ring,v:()=>{const L=S.cfg.slackL,R=S.cfg.slackR;return[[L,R],[near(L,.6),R],[near(L,-.6),R],[L,near(R,.6)],[L,near(R,-.6)]].map(([a,b])=>({slackL:a,slackR:b}))},l:o=>`左 ${o.slackL} 右 ${o.slackR}`},
  {t:"<b>第 4 步：总检查</b>　画一个 80 mm 的田字格。画完从正上方拍照，整张纸都拍进去，发给 Claude 算位置补偿。",f:null}];
let ti=0,tv=null,tuning=false;
const setAll=async o=>{for(const k in o)if(S.cfg[k]!=o[k]){await post("set",{k,v:o[k]});S&&(S.cfg[k]=o[k])}};
const KEEP={get:()=>{try{return JSON.parse(localStorage.tune||"null")}catch(e){return null}},set:o=>{try{o?localStorage.tune=JSON.stringify(o):localStorage.removeItem("tune")}catch(e){}}};
let fixing=false;async function tuneFix(){ // 微调到一半断开或关了网页：连上后把原来的设置放回去
  const o=KEEP.get();if(!o||tuning||fixing||!S||!["idle","off"].includes(S.st))return;fixing=true;try{await setAll(o);KEEP.set(null);toast("微调没做完，已恢复原来的设置")}catch(e){}fixing=false}

function tuneUI(){const t=TUNE[ti],run=tuning,st=S&&S.st;$("#tNow").textContent=S?`现在：速度 ${S.cfg.speed}，补偿 左 ${S.cfg.slackL} 右 ${S.cfg.slackR}`:"";
  $("#tTxt").innerHTML=t.t;$("#tGo").textContent=!t.f?"画总检查图":tv?"再画一遍":"开始画";$("#tGo").className=tv?"btn":"btn main";$("#tGo").disabled=run||st!="idle";
  $("#tPick").hidden=!tv||run;if(t.q)$("#tAsk").innerHTML=t.q;$("#tBack").disabled=run||!ti;$("#tSkip").disabled=run||ti==TUNE.length-1;$$("#tBtns button").forEach(b=>b.disabled=st!="idle");
  if(!run&&st!="idle")$("#tGo").textContent=st=="off"?"先到“画图”点“启用舵机”":"等机器停下来"}
function tuneTo(i){ti=i;tv=null;show()}
$("#tBack").onclick=()=>tuneTo(ti-1);$("#tSkip").onclick=()=>tuneTo(ti+1);
async function tuneRun(){const t=TUNE[ti];
  if(!t.f){items=[{p:GRID.map(l=>l.map(q=>[...q])),x:0,y:0,s:100,r:0}];syncAdj();rebuild();$("#bStart").click();return}
  const list=t.v(),keep={speed:S.cfg.speed,slackL:S.cfg.slackL,slackR:S.cfg.slackR};let ok=false;tv=null;tuning=busy=true;KEEP.set(keep);
  try{for(let i=0;i<list.length;i++){
      const tip=`微调：正在画第 ${i+1} 种，共 ${list.length} 种`;$("#info").textContent=tip;await setAll(list[i]);items=[{p:t.f(i),x:0,y:0,s:100,r:0,k:true}];syncAdj();rebuild();await send(tip);$("#info").textContent=tip;
      let lost=0,q=null;for(;;){await new Promise(r=>setTimeout(r,250));try{q=await get("state");lost=0}catch(e){if(++lost>4)throw Error("写字机断开了，微调停下");continue}
        S=q;if(q.st=="off")throw Error("舵机停了，微调停下");if(q.st=="idle")break}
      if(q.done<q.total*.97)throw Error("已停止，微调没做完")}
    ok=true}catch(e){toast(e.message)}
  try{await setAll(keep);KEEP.set(null)}catch(e){}   // 没恢复成功的话，连上后 tuneFix 会再试
  items=[];syncAdj();rebuild();tuning=busy=false;
  if(ok){tv=list;const box=$("#tBtns");box.textContent="";list.forEach((o,i)=>{const b=document.createElement("button");b.className="btn";b.innerHTML=`<b>${i+1}</b>`;b.title=t.l(o);b.setAttribute("aria-label",`第 ${i+1} 种，${t.l(o)}`);b.onclick=async()=>{try{await setAll(o);await poll();toast(`已保存：${t.l(o)}`);tuneTo(ti+1)}catch(e){toast(e.message)}};box.append(b)});setTab("cal")}
  poll()}
$("#tGo").onclick=()=>{const low=S.cfg.camUp-S.cfg.camDown<20;ask(low?"抬笔太少，会拖线":"换好白纸了吗？",low?`写字抬笔只比落笔高 ${S.cfg.camUp-S.cfg.camDown}°，画出来不好比较。建议先做下面的“只校准凸轮”。`:"机器会自己连着画几种，中途想停就点“停止”或“急停”。手先离开。",low?"还是要画":"开始画",tuneRun)};
$("#estop").onclick=()=>cmd("estop");$("#bEnable").onclick=()=>cmd("enable");$("#bPause").onclick=()=>cmd("pause");$("#bResume").onclick=()=>cmd("resume");$("#bStop").onclick=()=>cmd("stop");
$("#pTop").onclick=()=>cmd("pen",{cam:S.cfg.camTop});$("#pUp").onclick=()=>cmd("pen",{cam:S.cfg.camUp});$("#pDown").onclick=()=>cmd("pen",{cam:S.cfg.camDown});$("#pLoad").onclick=()=>cmd("pen",{cam:0});
$$("[data-go]").forEach(b=>b.onclick=()=>{const[x,u]=b.dataset.go.split(",");cmd("go",{x,u})});
const pick=(sel,a,v,attr)=>$$(sel).forEach(b=>b.setAttribute(attr,b.dataset[a]==v));
function setTab(t){tab=t;calKey="";pick("nav button","t",t,"aria-selected");$$("[data-p]").forEach(p=>p.hidden=p.dataset.p!=t);$("#panel").scrollTop=0;show();if(!wide.matches)scrollTo(0,0)}
function setSrc(s){src=s;pick("#src button","s",s,"aria-pressed");$$("[data-src]").forEach(p=>p.hidden=p.dataset.src!=s);$("#adjHint").textContent=s=="hand"?"调的是最后画的那一笔。":"也可以直接在纸上拖动。调的是最后放的图案。";show()}
function setWhich(i){wi=+i;pick("#which button","i",i,"aria-pressed");$("#hint0").textContent=wi==2?"转到凸轮的臂水平朝后（指向电路仓），然后点：":"转到主动臂指向正前方（离开机器的方向），然后点：";$("#hint90").textContent=wi==2?"再转到凸轮的臂竖直朝上，然后点：":`再转到主动臂指向正${wi?"右":"左"}方，然后点：`;show()}
$$("nav button").forEach(b=>b.onclick=()=>setTab(b.dataset.t));$$("#src button").forEach(b=>b.onclick=()=>setSrc(b.dataset.s));$$("#which button").forEach(b=>b.onclick=()=>setWhich(b.dataset.i));
$("#asm").onclick=()=>ask("要重新校准吗？","舵机会马上转到正中间，手先离开。现在的校准会先存进记录，随时能恢复。","开始校准",()=>cmd("enable",{assembly:1}));
$$("#jog button").forEach(b=>b.onclick=()=>cmd("servo",{i:wi,us:Math.max(500,Math.min(2500,S.us[wi]+b.dataset.d*S.cfg.k[wi]))}));
$("#camGo").onclick=()=>ask("开始校准凸轮？",S.st=="off"?"舵机会启用，手臂回到中间，笔抬起。手先离开。":"左右臂不动，只动凸轮。","开始",()=>cmd("camcal"));
$$("#camJog button").forEach(b=>b.onclick=()=>cmd("servo",{i:2,us:cl(S.us[2]+b.dataset.d*S.cfg.k[2],500,2500)}));
const camTo=a=>cmd("servo",{i:2,us:cl(S.cfg.center[2]+(a-45)*S.cfg.k[2],500,2500)});$$("#camBox [data-set]").forEach(b=>b.onclick=()=>cmd("camset",{up:b.dataset.set}));$$("#camBox [data-try]").forEach(b=>b.onclick=()=>camTo(S.cfg[b.dataset.try]));$("#camEnd").onclick=()=>cmd("home");
$("#c0").onclick=()=>cmd("cal",{i:wi,deg:0});$("#c90").onclick=()=>cmd("cal",{i:wi,deg:90});$("#calDone").onclick=()=>cmd("home");
$("#reset").onclick=()=>ask("恢复出厂设置？","校准和所有设置都会变回出厂值。现在的校准会先存进记录。","清掉并恢复",()=>cmd("reset"));
const SET=[["笔",[["penD","笔杆直径","mm",7,12,.1],["camDown","写字落笔","度，越小压得越实",-40,100,1],["camUp","写字抬笔","度，笔画之间小抬",-30,130,1],["camTop","彻底抬笔","度，开始前、暂停、画完时",-30,130,1]]],["速度",[["speed","画线速度","mm/s，越慢越稳",2,80,1],["travel","空走速度","mm/s，抬笔移动时",5,120,1],["accel","加速度","mm/s²，越小越柔",20,600,10]]],["间隙补偿",[["slackL","左臂","度",0,5,.1],["slackR","右臂","度",0,5,.1]]]];
for(const[t,g]of SET){const d=document.createElement("div");d.className=$("#sets").children.length?"sec":"";const h=document.createElement("h2");h.textContent=t;d.append(h);
  for(const[k,n,u,a,b,s]of g){const r=document.createElement("div");r.className="set";r.innerHTML=`<label for="s_${k}">${n}<small>${u}</small></label><div class="stp"><button aria-label="${n}减小">−</button><input id="s_${k}" type="number" inputmode="decimal" min="${a}" max="${b}" step="${s}"><button aria-label="${n}增大">+</button></div>`;
    const i=r.querySelector("input"),save=v=>cmd("set",{k,v}).then(()=>{i.blur();show()});i.onchange=()=>save(i.value);let tm;
    const go=q=>{if(!S)return;i.value=+cl(+i.value+q*s,a,b).toFixed(1);S.cfg[k]=+i.value;clearTimeout(tm);tm=setTimeout(()=>save(i.value),350)};const[m,p]=r.querySelectorAll("button");m.onclick=()=>go(-1);p.onclick=()=>go(1);d.append(r)}
  $("#sets").append(d)}
syncAdj();setTab("draw");setSrc("hand");setWhich(0);rebuild();addEventListener("resize",paint);if(window.ResizeObserver)new ResizeObserver(paint).observe($(".stage"));
