# 把网页源文件拼成固件用的 web.h / hz.h 和 Mac 蓝牙版网页。在任何目录运行：python3 web/make.py
import os,re,base64
R=os.path.dirname(os.path.dirname(os.path.abspath(__file__)))+'/';os.chdir(R)
o=open('web/core.html').read();h=open('web/head.html').read();t=open('web/tail.js').read()
font=re.search(r'<select id="font">.*?</select>',o,re.S).group(0);h=h.replace('FONT_HERE','      <label for="font">字体'+font+'</label>')
js=o[o.index('<script>'):o.index('/* ---------- 画面 ---------- */')]
a='out=s;outLen=0;';assert js.count(a)==1
b='outLen+=dist(l[i-1],l[i]);\n  show();';assert js.count(b)==1;js=js.replace(b,b.replace('show();','check();show();'))
i=js.index('/* ---------- 和 ESP32 通信');j=js.index('/* ---------- 线条处理');js=js[:i]+open('web/net.js').read()+js[j:]
font=font.replace('<select id="font">','<select id="font"><option value="hz">标准笔画（写汉字用这个）</option>');h=re.sub(r'<select id="font">.*?</select>',lambda m:font,h,flags=re.S)
page=h+js+t+'</script>\n</body>\n</html>\n'
pw=re.search(r'AP_PASS "([^"]+)"',open('firmware/FiveBarPlotter/config.h').read()).group(1)
open('web/page.html','w').write(page)
open('mac/写字机（Mac蓝牙版）.html','w').write(page.replace('@PASS@',pw).replace('<script>\n"use strict"','<!-- 汉字笔画数据来自 hanzi-writer-data / Make Me a Hanzi，按 Arphic Public License 授权（ARPHICPL.TXT）。2026-12-26 修改：只留笔画中线、减点、换格式 -->\n<script id="hzd"type="text/plain">'+base64.b64encode(open('web/hz.bin.gz','rb').read()).decode()+'</script>\n<script>\n"use strict"',1))
page=page.replace('@PASS@','')
open('firmware/FiveBarPlotter/web.h','w').write(o[:o.index('R"HTML(')]+'R"HTML('+page+')HTML";\n');print(len(page.encode()),'字节')

z=open('web/hz.bin.gz','rb').read()
with open('firmware/FiveBarPlotter/hz.h','w') as f:
    f.write('// 汉字笔画中线（gzip）。来自 hanzi-writer-data / Make Me a Hanzi，文鼎字体公众许可，见 ARPHICPL.TXT。2026-12-26 修改：只留笔画中线、减点、缩到 0-255 坐标、改成二进制\n#pragma once\nstatic const size_t HZ_LEN = %d;\nstatic const unsigned char HZ[] = {\n'%len(z))
    for i in range(0,len(z),64): f.write(','.join(map(str,z[i:i+64]))+',\n')
    f.write('};\n')
