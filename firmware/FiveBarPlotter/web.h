// 手机网页，存在 ESP32 里，不需要外网
#pragma once
#include <pgmspace.h>
static const char WEB_PAGE[] PROGMEM = R"HTML(<!doctype html>
<html lang="zh-CN">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover">
<meta name="theme-color" content="#1d4a42">
<title>五连杆写字机</title>
<style>
:root{--mat:#1f5148;--mat2:#2b6459;--matline:#3a7568;--matink:#a9cfc4;--bg:#f3f6f4;--card:#fff;--ink:#16211e;--mut:#566762;--line:#d6dfdb;--soft:#e9efec;--acc:#17695a;--accink:#fff;--tint:#dcece6;--red:#c8321f;--redsoft:#fbe9e5;--paper:#fff;--pen:#1a2b52;--ghost:#c3c9d4;--r:14px}
@media(prefers-color-scheme:dark){:root{--mat:#16372f;--mat2:#1d463c;--matline:#2a584c;--matink:#86b0a4;--bg:#101614;--card:#19211e;--ink:#e9f0ed;--mut:#9aaba5;--line:#2d3a35;--soft:#232d29;--acc:#5cc3a9;--accink:#06231c;--tint:#21423a;--red:#d8432f;--redsoft:#3a1d18;--paper:#f4f3ee}}
*{box-sizing:border-box;-webkit-tap-highlight-color:transparent}
[hidden]{display:none!important}
html{-webkit-text-size-adjust:100%}
body{margin:0;background:var(--bg);color:var(--ink);font:16px/1.5 system-ui,-apple-system,"PingFang SC","HarmonyOS Sans SC","Microsoft YaHei",sans-serif}
button,select,input,textarea{font:inherit;color:inherit;margin:0}
button{cursor:pointer;touch-action:manipulation}
button:disabled{opacity:.4;cursor:default}
:focus-visible{outline:3px solid var(--acc);outline-offset:2px}
svg.i{width:22px;height:22px;fill:none;stroke:currentColor;stroke-width:1.8;stroke-linecap:round;stroke-linejoin:round;flex:none}
h1,h2,p{margin:0}
h2{font-size:17px;line-height:1.35}
.hint{font-size:14px;color:var(--mut)}
.num{font-variant-numeric:tabular-nums}

header{position:sticky;top:0;z-index:6;background:var(--mat);color:#fff;padding:calc(8px + env(safe-area-inset-top)) 16px 8px;display:flex;align-items:center;gap:12px}
header>div{flex:1;min-width:0}
h1{font-size:17px;line-height:1.3}
#status{font-size:14px;color:#cfe5de;display:flex;align-items:center;gap:7px}
#status::before{content:"";width:9px;height:9px;border-radius:50%;background:#8fa8a0;flex:none}
#status[data-c=ok]::before{background:#6fe0a8}#status[data-c=run]::before{background:#ffd257;animation:pulse 1.2s infinite}#status[data-c=bad]::before{background:#ff8d78}
@keyframes pulse{50%{opacity:.3}}
#estop{min-height:46px;padding:0 20px;border:0;border-radius:23px;background:var(--red);color:#fff;font-weight:700}

.btn{min-height:48px;padding:10px 18px;border-radius:12px;border:1px solid var(--line);background:var(--card);display:inline-flex;align-items:center;justify-content:center;gap:8px;font-weight:500}
.btn.main{background:var(--acc);border-color:var(--acc);color:var(--accink);font-weight:650}
.btn.danger{color:var(--red)}
@media(hover:hover){.btn:not(.main):hover:enabled,.tile:hover:enabled{border-color:var(--acc)}.btn.main:hover:enabled{filter:brightness(1.08)}}
.btn:active:enabled,.tile:active:enabled{transform:scale(.98)}

.stage{background:var(--mat)}
canvas{width:100%;display:block}
canvas.draw{touch-action:none;cursor:crosshair}canvas.drag{touch-action:none;cursor:grab}
.dock{background:var(--card);padding:10px 16px 12px;border-bottom:1px solid var(--line)}
#info{font-size:14px;color:var(--mut);min-height:21px}
.top{display:flex;align-items:center;gap:8px}.top p{flex:1;min-width:0}
.mini{min-height:44px;padding:0 14px;border:0;border-radius:11px;background:var(--soft);display:inline-flex;align-items:center;gap:6px;font-size:15px;white-space:nowrap}.mini .i{width:19px;height:19px}
#warn{font-size:14px;color:var(--red)}
#bar{height:6px;border-radius:3px;background:var(--soft);overflow:hidden;margin:8px 0 0}#bar i{display:block;height:100%;width:0;background:var(--acc);transition:width .3s}
#runs{display:flex;gap:8px;margin-top:10px}#runs .btn{flex:1}#runs .main{flex:2}
.panel{padding:16px 16px calc(92px + env(safe-area-inset-bottom))}
nav{position:fixed;left:0;right:0;bottom:0;z-index:6;background:var(--card);border-top:1px solid var(--line);display:flex;padding-bottom:env(safe-area-inset-bottom)}
nav button{flex:1;min-height:60px;border:0;background:none;color:var(--mut);display:flex;flex-direction:column;align-items:center;justify-content:center;gap:2px;font-size:13px}
nav button[aria-selected=true]{color:var(--acc);font-weight:650}
nav button:focus-visible{outline-offset:-4px}

.stack{display:grid;gap:14px;grid-template-columns:minmax(0,1fr)}
.stack+.stack,.sec{margin-top:22px;padding-top:20px;border-top:1px solid var(--line)}
.row{display:flex;gap:8px;flex-wrap:wrap}.row>.btn{flex:1 1 0;white-space:nowrap}
.seg{display:flex;gap:3px;background:var(--soft);border-radius:13px;padding:4px}
.seg button{flex:1;min-height:44px;border:0;border-radius:10px;background:none;color:var(--mut);padding:0 4px;white-space:nowrap}
.seg button[aria-pressed=true]{background:var(--card);color:var(--ink);font-weight:650;box-shadow:0 1px 3px #0002}
textarea,select,input[type=number]{width:100%;min-height:48px;border:1px solid var(--line);border-radius:12px;background:var(--card);padding:11px 14px}
textarea{resize:vertical;font-size:18px}
label{display:block;font-size:14px;color:var(--mut)}
label>textarea,label>select{margin-top:6px;color:var(--ink)}
label output{float:right;color:var(--ink);font-weight:600;font-variant-numeric:tabular-nums}
input[type=range]{width:100%;height:36px;accent-color:var(--acc);display:block}
.pick{border:2px dashed var(--line);border-radius:var(--r);padding:22px 16px;text-align:center;color:var(--ink);cursor:pointer;display:grid;gap:4px;justify-items:center;font-size:16px;font-weight:600}
.pick small{font-size:14px;font-weight:400;color:var(--mut)}
.pick input{position:absolute;opacity:0;width:1px;height:1px}.pick:focus-within{outline:3px solid var(--acc);outline-offset:2px}.pick .i{width:28px;height:28px;color:var(--acc)}
#pv{max-width:100%;max-height:110px;border-radius:8px}
.tiles{display:grid;grid-template-columns:repeat(3,minmax(0,1fr));gap:10px}
.tile{border:1px solid var(--line);border-radius:var(--r);background:var(--card);padding:12px 6px 10px;display:grid;gap:6px;justify-items:center;font-size:14px}
.tile svg{width:40px;height:40px;fill:none;stroke:var(--pen);stroke-width:2.2;stroke-linejoin:round;stroke-linecap:round}
@media(prefers-color-scheme:dark){.tile svg{stroke:var(--ink)}}
.two{display:grid;grid-template-columns:minmax(0,1fr) minmax(0,1fr);gap:4px 18px}
.pad{position:relative;background:var(--mat);border-radius:var(--r);padding:14px;display:grid;grid-template-columns:repeat(3,minmax(0,1fr));gap:10px}
.pad .btn{border-color:transparent;padding:6px;min-height:56px;font-size:15px;color:var(--ink)}
.pad .btn:nth-child(1){grid-area:1/1}.pad .btn:nth-child(2){grid-area:1/3}.pad .btn:nth-child(3){grid-area:2/2}.pad .btn:nth-child(4){grid-area:3/1}.pad .btn:nth-child(5){grid-area:3/3}
.pad .main{color:var(--accink)}.pad .btn:not(.main){background:var(--card)}
.pad span{grid-area:1/2;align-self:center;text-align:center;font-size:13px;color:var(--matink)}.pad span+span{grid-area:3/2}
.big{font-size:34px;line-height:1.2;font-weight:650;text-align:center}
.jog{display:grid;grid-template-columns:repeat(4,1fr);gap:8px}.jog .btn{padding:8px 2px}
.step{background:var(--tint);border-radius:var(--r);padding:14px;display:grid;gap:10px;font-size:15px}
.set{display:flex;align-items:center;gap:12px;padding:12px 0;border-bottom:1px solid var(--line)}
.set:last-child{border:0}.set>label{flex:1;font-size:16px;color:var(--ink)}.set small{display:block;font-size:13px;color:var(--mut)}
.cal{display:flex;align-items:center;gap:12px;min-height:56px;border-bottom:1px solid var(--line)}.cal:last-child{border:0}.cal span{flex:1}.cal small{display:block;font-size:13px;color:var(--mut)}.cal b{color:var(--acc);font-weight:650;padding-right:6px}.cal .btn{min-height:44px}
.stp{display:flex;border:1px solid var(--line);border-radius:12px;background:var(--card);overflow:hidden;flex:none}
.stp button{width:44px;min-height:46px;border:0;background:none;font-size:20px}.stp button:focus-visible,.stp input:focus-visible{outline-offset:-3px}
.stp input{width:62px;min-height:46px;border:0;border-radius:0;padding:0;text-align:center;background:none;appearance:textfield;-moz-appearance:textfield;font-weight:600}
.stp input::-webkit-inner-spin-button{appearance:none}
#note{background:var(--redsoft);color:var(--ink);padding:10px 16px;font-size:14px}
#toast{position:fixed;left:50%;bottom:calc(76px + env(safe-area-inset-bottom));transform:translateX(-50%);background:var(--ink);color:var(--bg);padding:11px 18px;border-radius:12px;width:max-content;max-width:calc(100vw - 32px);font-size:15px;z-index:9}
#ask{position:fixed;inset:0;z-index:10;background:#0009;display:grid;place-items:center;padding:20px}
#ask>div{background:var(--card);border-radius:18px;padding:22px;max-width:380px;width:100%;display:grid;gap:10px}#ask .row{margin-top:8px}

@media(max-width:899px){.only .left{display:none}}
@media(min-width:900px){
body{height:100vh;height:100dvh;display:flex;flex-direction:column;overflow:hidden}
header{position:static;padding:10px 24px;background:color-mix(in srgb,var(--mat) 84%,#000)}
main{flex:1;min-height:0;display:grid;grid-template-columns:minmax(0,1fr) clamp(370px,31vw,440px);grid-template-rows:auto minmax(0,1fr)}
#note{grid-column:1/-1;padding:10px 24px}
.left{grid-row:2;display:flex;flex-direction:column;min-height:0;background:var(--mat)}
.stage{flex:1;min-height:0;position:relative}canvas{position:absolute;inset:0;height:100%}
.dock{margin:0 24px 24px;border:0;border-radius:18px;padding:14px 16px 14px 20px;display:grid;grid-template-columns:minmax(0,1fr) auto;gap:0 20px;align-items:center}
#runs{margin:0}#runs .btn{flex:none}#runs .main{min-width:150px}
.right{grid-row:2;display:flex;flex-direction:column;min-height:0;background:var(--bg);border-left:1px solid var(--line)}
nav{position:static;order:-1;border:0;border-bottom:1px solid var(--line)}nav button{border-bottom:3px solid transparent;border-top:3px solid transparent}nav button[aria-selected=true]{border-bottom-color:var(--acc)}
.panel{flex:1;overflow:auto;padding:22px 24px 32px}
#toast{bottom:130px}
}
@media(prefers-reduced-motion:reduce){*{animation:none!important;transition:none!important}}
</style>
</head>
<body>
<svg hidden><defs>
<symbol id="i-draw" viewBox="0 0 24 24"><path d="M4 20l1-5L16 4l4 4L9 19zM13.500 6.500l4 4"/></symbol>
<symbol id="i-move" viewBox="0 0 24 24"><path d="M12 3v18M3 12h18M9 6l3-3 3 3M9 18l3 3 3-3M6 9l-3 3 3 3M18 9l3 3-3 3"/></symbol>
<symbol id="i-cal" viewBox="0 0 24 24"><path d="M4 20V4l16 16zM8 16v-3l3 3z"/></symbol>
<symbol id="i-set" viewBox="0 0 24 24"><path d="M4 7h9M19 7h1M4 17h1M11 17h9"/><circle cx="16" cy="7" r="2.500"/><circle cx="8" cy="17" r="2.500"/></symbol>
<symbol id="i-img" viewBox="0 0 24 24"><rect x="3" y="4" width="18" height="16" rx="3"/><path d="M4 17l5-5 4 4 3-3 4 4"/><circle cx="15.500" cy="8.500" r="1.200"/></symbol>
<symbol id="i-undo" viewBox="0 0 24 24"><path d="M8 5L4 9l4 4M4 9h10a5.500 5.500 0 010 11H8"/></symbol>
<symbol id="i-bin" viewBox="0 0 24 24"><path d="M4 7h16M9 7V4h6v3M6 7l1 13h10l1-13M10 11v5M14 11v5"/></symbol>
<symbol id="i-up" viewBox="0 0 24 24"><path d="M12 15V3M7 8l5-5 5 5M4 21h16"/></symbol>
<symbol id="i-down" viewBox="0 0 24 24"><path d="M12 3v12M7 10l5 5 5-5M4 21h16"/></symbol>
</defs></svg>
<header><div><h1>五连杆写字机</h1><span id="status" role="status">正在连接…</span></div><button id="estop">急停</button></header>
<main>
<div id="note" hidden></div>
<section class="left">
  <div class="stage"><canvas id="cv" aria-label="画纸预览。手绘时可以直接在上面画，其他时候可以拖动图案"></canvas></div>
  <div class="dock">
    <div>
    <div class="top"><p id="info" class="num"></p><button class="mini" id="undo"><svg class="i"><use href="#i-undo"/></svg>撤销</button><button class="mini" id="clear"><svg class="i"><use href="#i-bin"/></svg>清空</button></div>
    <p id="warn" hidden></p>
    <div id="bar"><i></i></div>
    </div>
    <div id="runs">
      <button class="btn main" id="bLink" hidden>连接蓝牙</button>
      <button class="btn main" id="bEnable">启用舵机</button>
      <button class="btn main" id="bStart">开始画</button>
      <button class="btn" id="bPause">暂停</button>
      <button class="btn main" id="bResume">继续</button>
      <button class="btn" id="bStop">停止并归位</button>
    </div>
  </div>
</section>
<section class="right">
  <div class="panel" id="panel">
  <div data-p="draw">
    <div class="stack">
    <div class="seg" id="src"><button data-s="hand">手绘</button><button data-s="text">文字</button><button data-s="shape">图形</button><button data-s="img">图片</button><button data-s="svg">SVG</button></div>
    <p class="hint" data-src="hand">用手指或鼠标，直接在白纸上画。</p>
    <div class="stack" data-src="text">
      <label for="txt">要写的字，可以换行<textarea id="txt" rows="2" maxlength="200">你好</textarea></label>
      <label for="font">字体<select id="font"><option value="hz">标准笔画（写汉字用这个）</option><option value='"PingFang SC","Microsoft YaHei","Noto Sans CJK SC",sans-serif'>黑体</option><option value='"Kaiti SC",STKaiti,KaiTi,"PingFang SC",serif'>楷体（手机没有时用黑体）</option><option value='"Snell Roundhand","Dancing Script",cursive'>英文手写体</option></select></label>
      <button class="btn main" id="addText">放到纸上</button>
    </div>
    <div class="tiles" data-src="shape" id="shapes">
      <button class="tile" data-k="circle"><svg viewBox="0 0 40 40"><circle cx="20" cy="20" r="15"/></svg>圆</button>
      <button class="tile" data-k="star"><svg viewBox="0 0 40 40"><path d="M20 4l9.400 28.900L4.800 15h30.400L10.600 32.900z"/></svg>五角星</button>
      <button class="tile" data-k="heart"><svg viewBox="0 0 40 40"><path d="M20 34C8 25 4 19 5 13c1.200-7 11-8 15-1 4-7 13.800-6 15 1 1 6-3 12-15 21z"/></svg>爱心</button>
      <button class="tile" data-k="spiral"><svg viewBox="0 0 40 40"><path d="M20 20c2-3 6 0 4 4s-10 3-11-3 5-11 12-9 10 10 7 16-11 9-18 6S4 23 5 17 12 5 19 4"/></svg>螺旋</button>
      <button class="tile" data-k="box"><svg viewBox="0 0 40 40"><path d="M6 6h28v28H6z"/></svg>50 mm 方框</button>
    </div>
    <div class="stack" data-src="img">
      <label class="pick" for="fImg"><svg class="i" id="pi"><use href="#i-img"/></svg><img id="pv" alt="选好的图片" hidden><span id="pn">选一张图片</span><small>线条清楚、背景干净的效果最好</small><input type="file" id="fImg" accept="image/*"></label>
      <label for="mode">画法<select id="mode"><option value="edge">描轮廓</option><option value="thin">描中线（线稿、手写字）</option><option value="hatch">排线填充</option></select></label>
      <label>深浅界线<output id="oTh"></output><input type="range" id="th" min="20" max="235" value="128"></label>
      <button class="btn main" id="addImg" disabled>放到纸上</button>
    </div>
    <div data-src="svg"><label class="pick" for="fSvg"><svg class="i"><use href="#i-draw"/></svg>选一个 SVG 文件<small>文字要先转成路径</small><input type="file" id="fSvg" accept=".svg,image/svg+xml"></label></div>
    </div>
    <div class="stack" id="adj">
      <div><h2>调整图案</h2><p class="hint" id="adjHint"></p></div>
      <label>大小<output id="oS"></output><input type="range" id="aS" min="5" max="250"></label>
      <div class="two"><label>左右<output id="oX"></output><input type="range" id="aX" min="-50" max="50"></label><label>前后<output id="oY"></output><input type="range" id="aY" min="0" max="100"></label></div>
      <label>旋转<output id="oR"></output><input type="range" id="aR" min="-180" max="180"></label>
    </div>
  </div>

  <div data-p="move" hidden>
    <div class="stack">
      <h2>笔</h2>
      <div class="row"><button class="btn" id="pUp"><svg class="i"><use href="#i-up"/></svg>写字抬笔</button><button class="btn" id="pDown"><svg class="i"><use href="#i-down"/></svg>写字落笔</button></div>
      <button class="btn" id="pTop"><svg class="i"><use href="#i-up"/></svg>彻底抬笔</button>
      <div class="step"><p><b>装笔</b>：先点“装笔位置”，让笔尖刚碰到纸，再拧紧锁笔螺丝。</p><button class="btn" id="pLoad">装笔位置</button></div>
    </div>
    <div class="stack">
      <h2>移动</h2>
      <div class="pad"><button class="btn" data-go="-50,72">左后角</button><button class="btn" data-go="50,72">右后角</button><button class="btn main" data-go="0,122">回中间</button><button class="btn" data-go="-50,172">左前角</button><button class="btn" data-go="50,172">右前角</button><span>靠近机器</span><span>靠近你</span></div>
      <p class="hint">移动时笔的高度不变，记得先抬笔。<span id="goHint"></span></p>
    </div>
  </div>

  <div data-p="cal" hidden>
    <div class="stack" id="tune">
      <div><h2>微调（减少抖动和变形）</h2><p class="hint">机器会画几种样子，每种旁边有编号。你挑最好的，它就记住。每一步换一张白纸。</p></div>
      <p class="hint" id="tNow"></p>
      <div class="step"><p id="tTxt"></p><button class="btn main" id="tGo"></button>
        <div id="tPick" hidden><p id="tAsk" style="margin-bottom:10px"></p><div class="jog" id="tBtns"></div></div></div>
      <div class="row"><button class="btn" id="tBack">上一步</button><button class="btn" id="tSkip">跳过这步</button></div>
    </div>
    <div class="stack">
      <h2>检查准不准</h2>
      <p class="hint">画一个 80 mm 的田字格，用尺子量四条边和对角线。</p>
      <button class="btn" id="grid">把校准网格放到纸上</button>
    </div>
    <div class="stack">
      <div><h2>校准记录</h2><p class="hint">自动保留最近 5 份，断电也在。画歪了就恢复以前的一份。</p></div>
      <div id="cals"></div>
    </div>
    <div class="stack">
      <div><h2>只校准凸轮</h2><p class="hint">笔抬不够高、蹭到纸，或者落笔碰不到纸时用。先放好纸、装好笔。左右臂的校准不会变。</p></div>
      <button class="btn main" id="camGo">开始校准凸轮</button>
      <div class="stack" id="camBox" hidden>
        <p id="camNow" class="big num"></p>
        <div class="jog" id="camJog"><button class="btn" data-d="-10">−10°</button><button class="btn" data-d="-1">−1°</button><button class="btn" data-d="1">+1°</button><button class="btn" data-d="10">+10°</button></div>
        <div class="step"><p><b>1 写字落笔</b>　用负号往下放，笔尖碰到纸后<b>再点一次 −10°</b>，让笔自己压在纸上，凸轮就不用一直扛着重量：</p><div class="row"><button class="btn" data-set="0">定这里</button><button class="btn" data-try="camDown">试一下</button></div></div>
        <div class="step"><p><b>2 写字抬笔</b>　用加号抬一点点，笔尖离纸 2～3 mm：</p><div class="row"><button class="btn" data-set="1">定这里</button><button class="btn" data-try="camUp">试一下</button></div></div>
        <div class="step"><p><b>3 彻底抬笔</b>　再往上抬到最高，换纸、画完时用：</p><div class="row"><button class="btn" data-set="2">定这里</button><button class="btn" data-try="camTop">试一下</button></div></div>
        <p class="hint" id="camTip"></p>
        <button class="btn main" id="camEnd">完成并归位</button>
      </div>
    </div>
    <div class="stack">
      <div><h2>重新校准全部</h2><p class="hint">只有拆过舵盘或手臂才需要做。现在的校准会先存进上面的记录。</p></div>
      <div class="step"><p><b>第 1 步</b>　让三个舵机转到正中间，再装舵盘：左右主动臂向外张开约 60°，凸轮的臂朝后上方约 45°。</p><button class="btn main" id="asm">进入安装模式</button></div>
      <p><b>第 2 步</b>　告诉程序真实角度。三个都要记 0° 和 90°。</p>
      <div class="seg" id="which"><button data-i="0">左臂</button><button data-i="1">右臂</button><button data-i="2">凸轮</button></div>
      <p id="now" class="big num"></p>
      <div class="jog" id="jog"><button class="btn" data-d="-10">−10°</button><button class="btn" data-d="-1">−1°</button><button class="btn" data-d="1">+1°</button><button class="btn" data-d="10">+10°</button></div>
      <div class="step"><p id="hint0"></p><button class="btn" id="c0">记为 0°</button></div>
      <div class="step"><p id="hint90"></p><button class="btn" id="c90">记为 90°</button></div>
      <p><b>第 3 步</b>　三个都记完，再点下面。</p>
      <button class="btn main" id="calDone">完成并归位</button>
    </div>
  </div>

  <div data-p="set" hidden>
    <div id="sets"></div>
    <p class="hint" style="margin-top:14px">改完自动保存，断电也不会丢。</p>
    <div class="sec stack"><p class="hint">恢复出厂设置会清掉校准，之后可以从“校准记录”里恢复。舵机没启用时才能点。</p><button class="btn danger" id="reset">恢复出厂设置</button></div>
  </div>
  </div>
  <nav role="tablist"><button role="tab" data-t="draw"><svg class="i"><use href="#i-draw"/></svg>画图</button><button role="tab" data-t="move"><svg class="i"><use href="#i-move"/></svg>手动</button><button role="tab" data-t="cal"><svg class="i"><use href="#i-cal"/></svg>校准</button><button role="tab" data-t="set"><svg class="i"><use href="#i-set"/></svg>设置</button></nav>
</section>
</main>
<div id="ask" role="dialog" aria-modal="true" aria-labelledby="askT" hidden><div><h2 id="askT"></h2><p id="askP" class="hint"></p><div class="row"><button class="btn" id="askN">取消</button><button class="btn main" id="askY"></button></div></div></div>
<div id="toast" role="alert" hidden></div>
<script>
"use strict";
const $=s=>document.querySelector(s),$$=s=>[...document.querySelectorAll(s)];
const AX=50,U0=72,SZ=100,SPAN=72,L1=75,L2=125,D2R=Math.PI/180,MAXP=12000;
let S=null,items=[],live=null,tab="draw",src="hand",wi=0,busy=false,out=[],outLen=0,cut=false,raw=null,misses=0;

/* ---------- 和 ESP32 通信：Wi-Fi 打开走网络，电脑上双击打开走蓝牙 ---------- */
const BT=location.protocol=="file:"||location.hash=="#bt",UU=n=>`6f1d000${n}-5a3c-4b8e-9d27-3c1e5a7b9f10`,PASS="";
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

/* ---------- 线条处理 ---------- */
const dist=(a,b)=>Math.hypot(a[0]-b[0],a[1]-b[1]);
function simplify(p,e){
  if(p.length<3)return p;const keep=new Uint8Array(p.length),st=[[0,p.length-1]];keep[0]=keep[p.length-1]=1;
  while(st.length){const[a,b]=st.pop(),A=p[a],B=p[b],dx=B[0]-A[0],dy=B[1]-A[1],q=dx*dx+dy*dy;let m=e,k=-1;
    for(let i=a+1;i<b;i++){const t=q?Math.max(0,Math.min(1,((p[i][0]-A[0])*dx+(p[i][1]-A[1])*dy)/q)):0,d=Math.hypot(p[i][0]-A[0]-t*dx,p[i][1]-A[1]-t*dy);if(d>m){m=d;k=i}}
    if(k>0){keep[k]=1;st.push([a,k],[k,b])}}
  return p.filter((_,i)=>keep[i]);
}
function clip(p){ // 裁到可画范围，超出时断成几笔
  const r=[];let cur=null;
  for(let i=1;i<p.length;i++){const a=p[i-1],b=p[i],d=[b[0]-a[0],b[1]-a[1]];let t0=0,t1=1,ok=true;
    for(const[n,q]of[[-d[0],a[0]+AX],[d[0],AX-a[0]],[-d[1],a[1]],[d[1],SZ-a[1]]]){if(n==0){if(q<0)ok=false}else{const t=q/n;if(n<0)t0=Math.max(t0,t);else t1=Math.min(t1,t)}}
    if(!ok||t0>t1){cur=null;cut=true;continue}
    if(t0>0||t1<1)cut=true;
    const A=[a[0]+d[0]*t0,a[1]+d[1]*t0],B=[a[0]+d[0]*t1,a[1]+d[1]*t1];
    if(!cur||t0>0){cur=[A];r.push(cur)}cur.push(B);if(t1<1)cur=null}
  return r;
}
function order(s){ // 每次接着画最近的一笔，少走空路
  const r=[],used=new Uint8Array(s.length);let at=[0,50];
  for(let k=0;k<s.length;k++){let b=-1,rev=false,m=1e9;
    for(let i=0;i<s.length;i++){if(used[i])continue;const d0=dist(at,s[i][0]),d1=dist(at,s[i][s[i].length-1]);if(d0<m){m=d0;b=i;rev=false}if(d1<m){m=d1;b=i;rev=true}}
    used[b]=1;const p=rev?[...s[b]].reverse():s[b],l=r[r.length-1];
    if(l&&m<.25)l.push(...p.slice(m<.01?1:0));else r.push([...p]);at=p[p.length-1]}
  return r;
}
function place(it){const c=Math.cos(it.r*D2R),s=Math.sin(it.r*D2R),k=it.s/100;return it.p.map(l=>l.map(([x,y])=>[it.x+k*(x*c-y*s),it.y+k*(x*s+y*c)]))}
function rebuild(){
  cut=false;let s=[],keep=[];
  for(const it of items)for(const l of place(it))for(const c of clip(l)){const q=simplify(c,.06);if(q.length>1)(it.k?keep:s).push(q)}
  if(s.length<2500)s=order(s);
  s=s.concat(keep);   // 汉字按笔顺写，不重新排
  out=s;outLen=0;for(const l of s)for(let i=1;i<l.length;i++)outLen+=dist(l[i-1],l[i]);
  check();show();
}
function addItem(p,size,han){ // 居中，长边缩放到 size mm
  p=p.filter(l=>l.length>1);if(!p.length){toast("没有找到可以画的线条");return}
  let a=1e9,b=1e9,c=-1e9,d=-1e9;for(const l of p)for(const[x,y]of l){a=Math.min(a,x);b=Math.min(b,y);c=Math.max(c,x);d=Math.max(d,y)}
  const k=size/Math.max(c-a,d-b,1e-6);
  items.push({p:p.map(l=>l.map(([x,y])=>[(x-(a+c)/2)*k,(y-(b+d)/2)*k])),x:0,y:50,s:100,r:0,k:!!han});syncAdj();rebuild();
}

/* ---------- 点阵转线条：细化成单线再描出来 ---------- */
function thin(g,w,h){
  let ch=true;const at=(x,y)=>g[y*w+x];
  while(ch){ch=false;for(let s=0;s<2;s++){const del=[];
    for(let y=1;y<h-1;y++)for(let x=1;x<w-1;x++){if(!at(x,y))continue;
      const n=[at(x,y-1),at(x+1,y-1),at(x+1,y),at(x+1,y+1),at(x,y+1),at(x-1,y+1),at(x-1,y),at(x-1,y-1)];let b=0,a=0;
      for(let i=0;i<8;i++){b+=n[i];if(!n[i]&&n[(i+1)%8])a++}
      if(b>=2&&b<=6&&a==1&&(s?!(n[0]&&n[2]&&n[6])&&!(n[0]&&n[4]&&n[6]):!(n[0]&&n[2]&&n[4])&&!(n[2]&&n[4]&&n[6])))del.push(y*w+x)}
    if(del.length)ch=true;for(const i of del)g[i]=0}}
  return g;
}
function trace(g,w,h,spur){
  const N=[[1,0],[0,1],[-1,0],[0,-1],[1,1],[-1,1],[-1,-1],[1,-1]],on=(x,y)=>x>=0&&y>=0&&x<w&&y<h&&g[y*w+x];
  const nb=i=>{const x=i%w,y=(i-x)/w,r=[];for(let k=0;k<8;k++){const[a,b]=N[k];if(on(x+a,y+b)&&(k<4||!on(x+a,y)&&!on(x,y+b)))r.push((y+b)*w+x+a)}return r};
  const seen=new Set,key=(a,b)=>a<b?a*w*h+b:b*w*h+a,nodes=[],rest=[],res=[];
  for(let i=0;i<w*h;i++)if(g[i]){const d=nb(i).length;(d==2?rest:nodes).push(i);if(!d)res.push([[i%w,(i/w|0)],[i%w+.6,(i/w|0)]])}
  const walk=(a,b)=>{const p=[a];let pre=a,cur=b;seen.add(key(a,b));for(;;){p.push(cur);const n=nb(cur);if(n.length!=2)break;const nx=n[0]==pre?n[1]:n[0];if(seen.has(key(cur,nx)))break;seen.add(key(cur,nx));pre=cur;cur=nx}return p};
  const put=p=>{const da=nb(p[0]).length,db=nb(p[p.length-1]).length;if(p.length<spur&&(da==1&&db>2||db==1&&da>2))return;
    let q=p.map(i=>[i%w,(i/w|0)]);for(let k=0;k<2;k++)q=q.map((c,i)=>i&&i<q.length-1?[(q[i-1][0]+2*c[0]+q[i+1][0])/4,(q[i-1][1]+2*c[1]+q[i+1][1])/4]:c);res.push(simplify(q,.35))};
  for(const i of nodes)for(const j of nb(i))if(!seen.has(key(i,j)))put(walk(i,j));
  for(const i of rest)for(const j of nb(i))if(!seen.has(key(i,j)))put(walk(i,j));
  return res;
}
function bits(ctx,w,h,test){const d=ctx.getImageData(0,0,w,h).data,g=new Uint8Array(w*h);for(let y=1;y<h-1;y++)for(let x=1;x<w-1;x++){const i=(y*w+x)*4,a=d[i+3]/255;g[y*w+x]=test(255-a*(255-(d[i]*.3+d[i+1]*.59+d[i+2]*.11)))?1:0}return g}
function textLines(t,font){
  const ls=t.replace(/\s+$/,"").split("\n");if(!t.trim())return[];
  const c=document.createElement("canvas"),x=c.getContext("2d",{willReadFrequently:true});let f=110;x.font=f+"px "+font;
  let w=Math.max(...ls.map(l=>x.measureText(l).width));const k=Math.min(1,Math.sqrt(1.3e6/((w+60)*ls.length*f*1.35)),4000/w);f*=k;
  c.width=Math.ceil(w*k+60);c.height=Math.ceil(ls.length*f*1.35+40);x.font=f+"px "+font;x.textBaseline="middle";ls.forEach((l,i)=>x.fillText(l,30,20+f*1.35*(i+.5)));
  return trace(thin(bits(x,c.width,c.height,v=>v<128),c.width,c.height),c.width,c.height,f*.07);
}
function imgLines(){
  const m=$("#mode").value,th=+$("#th").value,k=Math.min(1,420/Math.max(raw.width,raw.height)),w=Math.max(3,Math.round(raw.width*k))+4,h=Math.max(3,Math.round(raw.height*k))+4;
  const c=document.createElement("canvas");c.width=w;c.height=h;const x=c.getContext("2d",{willReadFrequently:true});x.drawImage(raw,2,2,w-4,h-4);
  const g=bits(x,w,h,v=>v<th);
  if(m=="thin")return trace(thin(g,w,h),w,h,5);
  if(m=="hatch"){const r=[],st=Math.max(2,Math.round(Math.max(w,h)/90));for(let y=st,n=0;y<h;y+=st,n++){const row=[];let a=-1;for(let i=0;i<=w;i++){const o=i<w&&g[y*w+i];if(o&&a<0)a=i;if(!o&&a>=0){if(i-a>1)row.push([[a,y],[i-1,y]]);a=-1}}r.push(...(n%2?row.reverse().map(l=>l.reverse()):row))}return r}
  const e=new Uint8Array(w*h);for(let y=1;y<h-1;y++)for(let i=1;i<w-1;i++){const q=y*w+i;e[q]=g[q]&&(!g[q-1]||!g[q+1]||!g[q-w]||!g[q+w])?1:0}
  return trace(thin(e,w,h),w,h,3).filter(l=>{let s=0;for(let i=1;i<l.length;i++)s+=dist(l[i-1],l[i]);return s>4});
}

/* ---------- SVG：只取几何形状，其他内容一律不要 ---------- */
function svgLines(txt){
  const doc=new DOMParser().parseFromString(txt,"image/svg+xml"),root=doc.documentElement;
  if(doc.querySelector("parsererror")||root.localName!="svg")throw Error("这不是能读懂的 SVG 文件");
  const NS="http://www.w3.org/2000/svg",G=["path","rect","circle","ellipse","line","polyline","polygon"],AT=["d","x","y","x1","y1","x2","y2","cx","cy","r","rx","ry","width","height","points","transform"];
  const host=document.createElementNS(NS,"svg");host.setAttribute("style","position:absolute;left:-9999px;top:0;width:100px;height:100px");
  const copy=(from,to)=>{for(const e of from.children){const t=e.localName;if(t!="g"&&t!="a"&&t!="svg"&&!G.includes(t))continue;
    if(e.getAttribute("display")=="none"||/display\s*:\s*none/.test(e.getAttribute("style")||""))continue;
    const n=document.createElementNS(NS,G.includes(t)?t:"g");for(const a of AT)if(e.hasAttribute(a)&&(G.includes(t)||a=="transform"))n.setAttribute(a,e.getAttribute(a));to.append(n);if(!G.includes(t))copy(e,n)}};
  copy(root,host);document.body.append(host);const res=[];
  try{const b=host.getBBox(),big=Math.max(b.width,b.height)||1;
    for(const e of host.querySelectorAll(G.join())){let L=0;try{L=e.getTotalLength()}catch(_){}if(!L)continue;
      const m=e.getCTM(),sc=Math.sqrt(Math.abs(m.a*m.d-m.b*m.c))||1,n=Math.min(6000,Math.max(2,Math.ceil(L*sc/(big*sc0(host))*500))),st=L/n;let l=[],pv=null;
      for(let i=0;i<=n;i++){const q=e.getPointAtLength(L*i/n);if(pv&&Math.hypot(q.x-pv.x,q.y-pv.y)>st*1.02+1e-4*big){if(l.length>1)res.push(l);l=[]}l.push([m.a*q.x+m.c*q.y+m.e,m.b*q.x+m.d*q.y+m.f]);pv=q}
      if(l.length>1)res.push(l)}
  }finally{host.remove()}
  return res;
}
function sc0(h){const m=h.getCTM&&h.getCTM();return m?Math.abs(m.a)||1:1}

/* ---------- 内置图形 ---------- */
const curve=(n,f)=>Array.from({length:n+1},(_,i)=>f(i/n*2*Math.PI));
const GRID=[[[-40,10],[40,10]],[[40,50],[-40,50]],[[-40,90],[40,90]],[[40,90],[40,10]],[[0,10],[0,90]],[[-40,90],[-40,10]],curve(24,a=>[-20+4*Math.cos(a),30+4*Math.sin(a)])]; // 位置固定，靠里靠左的格子里有个小圆，用来认方向
const SH={box:()=>[[[0,0],[50,0],[50,50],[0,50],[0,0]]],circle:()=>[curve(90,a=>[Math.cos(a),Math.sin(a)])],star:()=>[curve(5,a=>[Math.sin(2*a),-Math.cos(2*a)])],
heart:()=>[curve(100,t=>[16*Math.sin(t)**3,-(13*Math.cos(t)-5*Math.cos(2*t)-2*Math.cos(3*t)-Math.cos(4*t))])],spiral:()=>[curve(500,t=>[t*Math.cos(t*8),t*Math.sin(t*8)])]};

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
</script>
</body>
</html>
)HTML";
