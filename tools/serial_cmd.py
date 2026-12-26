# 给板子发串口指令（Mac）。会让板子重启。例：python3 tools/serial_cmd.py /dev/cu.usbserial-XXXX state boots
import os,termios,fcntl,struct,time,sys,select
fd=os.open(sys.argv[1],os.O_RDWR|os.O_NOCTTY|os.O_NONBLOCK)
a=termios.tcgetattr(fd);a[0]=a[1]=a[3]=0;a[2]=termios.CS8|termios.CREAD|termios.CLOCAL;a[4]=a[5]=termios.B115200;termios.tcsetattr(fd,termios.TCSANOW,a)
DTR,RTS=2,4
def clr(b):fcntl.ioctl(fd,0x8004746B,struct.pack('i',b))
def st(b):fcntl.ioctl(fd,0x8004746C,struct.pack('i',b))
clr(DTR);st(RTS);time.sleep(.15);termios.tcflush(fd,termios.TCIFLUSH);clr(RTS)
import re
o=b''
def rd(T):
    global o
    t=time.time()
    while time.time()-t<T:
        if select.select([fd],[],[],.2)[0]: o+=os.read(fd,4096)
rd(4)
for x in sys.argv[2:]:
    if x.replace('.','').isdigit(): rd(float(x))
    else: os.write(fd,(x+'\n').encode());rd(.6)
a=termios.tcgetattr(fd);a[2]&=~termios.HUPCL;termios.tcsetattr(fd,termios.TCSANOW,a)
print(o.decode('utf8','replace')[-2600:])
