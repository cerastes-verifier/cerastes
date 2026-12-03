import re,sys
t=open(sys.argv[1]).read()
blocks=re.split(r'^=== ',t,flags=re.M)[1:]
res={}
for b in blocks:
    head,_,rest=b.partition('\n'); res[head]=rest
names=sorted({h.rsplit(' ',1)[0] for h in res})
for n in names:
    def summ(x):
        lines=[l for l in x.split('\n') if l.strip()]
        rc=lines[-1]; msg=''
        for l in lines[:-1]:
            m=re.search(r'error #cerastes-(\S+): (.*)',l)
            if m: msg=m.group(1)+': '+m.group(2); break
            if 'verified' in l or 'error' in l.lower() and not msg: msg=msg or l
        return rc,msg
    ra,ma=summ(res[n+' c23']) if n+' c23' in res else ('-',''); rc,mc=summ(res[n+' c++20'])
    if ra=='-': ma=mc; ra=rc
    print('##',n,ra,rc,'SAME' if ma==mc else 'DIFF')
    print('   ',ma[:400])
    if ma!=mc: print('   ++',mc[:400])
