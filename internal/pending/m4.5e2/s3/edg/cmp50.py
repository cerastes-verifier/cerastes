import re,sys,os,glob,json
out=sys.argv[1]; src=sys.argv[2]
LINE=re.compile(r'^"?[^"\n]*?/([\w.+-]+\.(?:c|cpp))"?(?::|, line )\s*(\d+):? error(?: #cerastes-)?(?:: )?(.*)$')
def parse(t):
    if 'verified (' in t and not re.search(r'error',t.split('verified (')[0][-1:] ): 
        pass
    rows=[]
    for l in t.split('\n'):
        m=LINE.match(l)
        if not m: continue
        ln=int(m.group(2)); rest=m.group(3)
        edg = '#cerastes-' in l
        if edg:
            mm=re.match(r'([\w-]+): (.*)',rest); cat,msg=(mm.group(1),mm.group(2)) if mm else ('?',rest)
            if cat=='internal_inconsistency': rows.append(('internal',cat,ln,msg))
            else: rows.append(('rejected','cerastes-'+cat,ln,msg))
        else:
            mm=re.match(r'([\w-]+): (.*)',rest); cat,msg=(mm.group(1),mm.group(2)) if mm else ('?',rest)
            rows.append(('error',cat,ln,msg))
    return rows
def key(r): 
    return ('error %s @ L%d'%(r[1],r[2]) if r[0]=='error' else '%s %s @ L%d'%(r[0],r[1],r[2]))
files=sorted(set(re.sub(r'\.(c23|c\+\+20)\.txt$','',os.path.basename(p)) for p in glob.glob(out+'/*.txt')))
res={}
for f in files:
    ex=[l.strip()[len('// expect: '):] for l in open(os.path.join(src,f)) if l.startswith('// expect:') and 'native-ok' not in l]
    for m in ('c23','c++20'):
        p=os.path.join(out,f+'.'+m+'.txt')
        if not os.path.exists(p): continue
        t=open(p).read()
        rc=int(re.search(r'rc=(\d+)',t).group(1)); tm=re.search(r'time=(\d+)',t).group(1)
        ver='verified (' in t
        rows=parse(t)
        internal=[r for r in rows if r[0]=='internal']
        got=['verified'] if ver else [key(r) for r in rows if r[0]!='internal']
        eset=set(ex); gset=set(got)
        if internal:
            sites=sorted(set(re.search(r'reached ([\w_]+)',r[3]).group(1) if 'reached' in r[3] else r[3][:60] for r in internal))
        else: sites=[]
        if ver and any(e!='verified' for e in ex): verdict='VERIFIES-AGAINST-ERROR-ROW'
        elif internal: verdict='WAITS' if all('Part C' in r[3] or 'record 0065' in r[3] for r in internal) else 'EXIT3-OTHER'
        elif eset==gset and rc in (0,1,2): verdict='MATCH'
        else: verdict='MISMATCH'
        res.setdefault(f,{})[m]=dict(rc=rc,time=tm,expect=ex,got=got,rows=rows,verdict=verdict,sites=sites,missing=sorted(eset-gset),extra=sorted(gset-eset))
json.dump(res,open(out+'.json','w'),default=list)
for f,d in res.items():
    ms=list(d)
    if len(ms)==2 and d['c23']['got']==d['c++20']['got'] and d['c23']['verdict']==d['c++20']['verdict'] and d['c23']['sites']==d['c++20']['sites']:
        ms=['both']; dd=d['c23']
        print('%-62s both        %-26s rc=%d %ss'%(f,dd['verdict'],dd['rc'],dd['time']))
    else:
        for m in ms:
            dd=d[m]; print('%-62s %-10s %-26s rc=%d %ss'%(f,m,dd['verdict'],dd['rc'],dd['time']))
