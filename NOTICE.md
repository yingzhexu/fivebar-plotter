# 第三方内容

汉字笔画数据**不是** MIT 授权，按 **Arphic Public License** 授权，全文见 [ARPHICPL.TXT](ARPHICPL.TXT)。

- 来源：[hanzi-writer-data](https://github.com/chanind/hanzi-writer-data) 2.0.1，数据来自 [Make Me a Hanzi](https://github.com/skishore/makemeahanzi) 和文鼎字体
- 包含这些数据的文件：`web/hz.bin.gz`、`firmware/FiveBarPlotter/hz.h`、`mac/写字机（Mac蓝牙版）.html` 里的笔画数据段
- 修改（2026-12-26）：只保留笔画中线，减少点数，坐标缩到 0–255，改成二进制并压缩。转换脚本是 `web/hz_make.py`

再分发这些文件时，请一起带上 ARPHICPL.TXT。
