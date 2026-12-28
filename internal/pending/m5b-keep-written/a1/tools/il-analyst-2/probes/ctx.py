#!/usr/bin/env python3
# ctx.py <src> "file:line[,line]" ... [-b N -a N]
import sys,re
src=sys.argv[1];B=int(sys.argv[2]);A=int(sys.argv[3])
for spec in sys.argv[4:]:
    f,ls=spec.split(':')
    L=open(f"{src}/{f}",errors='replace').read().split('\n')
    last=-100
    for n in map(int,ls.split(',')):
        lo=max(0,n-1-B); hi=min(len(L),n+A)
        print(f"== {f}:{n}")
        for i in range(lo,hi):
            t=L[i].strip()
            if t and not t.startswith('#'):
                print(f"{i+1}{'*' if i+1==n else ' '}{L[i][:110]}")
