import sys,os,shutil
S=sys.argv[1];A=S+"/audit-RX4"
import re
for v in ("j5","base"):
    d=f"{A}/drv-{v}"; os.makedirs(d,exist_ok=True)
    for f in os.listdir(f"{S}/frozen/{v}"):
        b=open(f"{S}/frozen/{v}/{f}","rb").read()
        for m in set(re.findall(rb"/[^\0]*testdata/system_fixture/include\0",b)):
            new=(A+"/fx").encode(); assert len(new)<len(m); print(v,f,m)
            b=b.replace(m,new+b"\0"*(len(m)-len(new)))
        open(f"{d}/{f}","wb").write(b); shutil.copymode(f"{S}/frozen/{v}/{f}",f"{d}/{f}")
