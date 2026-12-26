/* ---------- 和 ESP32 通信：Wi-Fi 打开走网络，电脑上双击打开走蓝牙 ---------- */
const BT=location.protocol=="file:"||location.hash=="#bt",UU=n=>`6f1d000${n}-5a3c-4b8e-9d27-3c1e5a7b9f10`,PASS="@PASS@";
let tt;function toast(m){const t=$("#toast");t.textContent=m;t.hidden=false;clearTimeout(tt);tt=setTimeout(()=>t.hidden=true,3500)}
let seq=Date.now()%1e6,dev=null,rx=null,wait=null,chain=Promise.resolve(),buf=[],linking=false;
function onChunk(e){if(!wait)return;const v=e.target.value;for(let i=0;i<v.byteLength;i++)buf.push(v.getUint8(i));
  if(buf.length>=2&&buf.length>=2+(buf[0]|buf[1]<<8)){const s=new TextDecoder().decode(new Uint8Array(buf.slice(2,2+(buf[0]|buf[1]<<8)))),i=s.indexOf("\n"),h=s.slice(0,i).split(" ");buf=[];if(+h[0]&&+h[0]!=seq)return;const w=wait;wait=null;w({code:+h[1],text:s.slice(i+1)})}}
function lost(){if(S&&S.st=="starting")weak=true;rx=null;S=null;if(wait){const w=wait;wait=null;w(null)}show();if(dev)setTimeout(relink,1200)}
async function link(){const g=await dev.gatt.connect(),s=await g.getPrimaryService(UU(1)),t=await s.getCharacteristic(UU(3));t.oncharacteristicvaluechanged=onChunk;await t.startNotifications();rx=await s.getCharacteristic(UU(2))}
async function relink(){if(rx||linking||!dev)return;linking=true;show();for(let i=0;i<4&&!rx;i++){try{await link()}catch(e){await new Promise(r=>setTimeout(r,1500))}}linking=false;show();poll()}
async function btOpen(){
  if(!navigator.bluetooth){toast("这个浏览器不能用蓝牙，请用 Chrome 打开");return}
  try{if(!dev){dev=await navigator.bluetooth.requestDevice({filters:[{services:[UU(1)]}]});dev.addEventListener("gattserverdisconnected",lost)}}catch(e){if(e.name!="NotFoundError")toast("蓝牙打不开："+e.message);return}
  await relink();if(!rx){dev=null;toast("没连上。看看写字机有没有通电，手机有没有连着它的 Wi-Fi")}
}
function btSend(type,path,body){ // 一次只发一条，排队
  // 1.5 秒没回答就用同一个编号重发，板子不会重复执行；4 次都没有才算断开
  const run=async()=>{if(!rx)throw TypeError();const n=++seq,d=new TextEncoder().encode(`${PASS}\n${type}${n}\n${path}\n${body}`),m=new Uint8Array(d.length+2);m[0]=d.length&255;m[1]=d.length>>8;m.set(d,2);
    const late=ms=>new Promise(r=>setTimeout(()=>r(0),ms));
    for(let k=0;k<4&&rx;k++){buf=[];const got=new Promise(r=>wait=r),c=rx;
      const send=(async()=>{for(let i=0;i<m.length;i+=180)await c.writeValueWithResponse(m.slice(i,i+180));return 1})().catch(()=>0);
      if(await Promise.race([send,late(3000)])){const r=await Promise.race([got,late(1500)]);if(r)return r;if(r===null)break}
      wait=null;await late(k?800:300)}
    if(rx&&dev)dev.gatt.disconnect();throw TypeError()};
  const p=chain.then(run);chain=p.catch(()=>{});return p;
}
async function get(p){
  if(BT)return JSON.parse((await btSend("G","/api/"+p,"")).text);
  const c=new AbortController,k=setTimeout(()=>c.abort(),3000);try{return await(await fetch("/api/"+p,{signal:c.signal})).json()}finally{clearTimeout(k)}
}
async function post(p,args,body){
  const f=body==null?new URLSearchParams({...args,t:Math.floor(Date.now()/1000)}).toString():body,c=new AbortController,k=setTimeout(()=>c.abort(),6000);
  try{
    const j=BT?JSON.parse((await btSend(body==null?"F":"P","/api/"+p,f)).text):await(await fetch("/api/"+p,{method:"POST",signal:c.signal,headers:{"Content-Type":body==null?"application/x-www-form-urlencoded":"text/plain"},body:f})).json();
    if(!j.ok)throw Error(j.msg||"没有成功");return j;
  }catch(e){throw e.name=="AbortError"||e instanceof TypeError?Error(BT?"蓝牙断开了":"连不上写字机，检查 Wi-Fi"):e}finally{clearTimeout(k)}
}
async function cmd(p,args){try{const j=await post(p,args);if(j.msg)toast(j.msg);await poll();return true}catch(e){toast(e.message);return false}}
let polling=false,okAt=0,weak=false,upAt=0,reboot=false,lastSt="off";
// 启动舵机时突然没回应，多半是供电不足，板子掉电了
setInterval(()=>{if(okAt&&Date.now()-okAt>4500&&!document.hidden){if(S&&S.st=="starting")weak=true;show()}},1000);
async function poll(){
  if(BT&&!rx){S=null;show();return}
  if(polling)return;polling=true;
  try{S=await get("state");misses=0;okAt=Date.now();if(S.up<upAt&&lastSt!="off")reboot=true;upAt=S.up;lastSt=S.st;if(!["starting","off"].includes(S.st))reboot=weak=false}catch(e){if(++misses>2)S=null}finally{polling=false}
  show();
}
// 等整个页面准备好再开始读状态；出一次错也不能让它停下来
setTimeout(async function loop(){try{if(!document.hidden)await poll()}catch(e){console.error(e)}setTimeout(loop,S&&(S.st=="job"||S.st=="move"||S.st=="starting")?200:600)},0);

