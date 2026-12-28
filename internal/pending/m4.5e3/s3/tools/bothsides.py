import sys,re
# resolve conflicts by keeping both sides (theirs = m5b's section first, then ours), for append-only documents
for p in sys.argv[1:]:
    t=open(p).read(); n=0
    while True:
        m=re.search(r"<<<<<<< [^\n]*\n(.*?)=======\n(.*?)>>>>>>> [^\n]*\n",t,re.S)
        if not m: break
        a,b=m.group(1),m.group(2); n+=1
        t=t[:m.start()]+b.rstrip("\n")+"\n\n"+a.lstrip("\n")+t[m.end():]
    open(p,'w').write(t); print(p.split('/')[-1],n)
