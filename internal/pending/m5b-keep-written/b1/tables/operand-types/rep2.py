import sys,json,re,collections
lang=sys.argv[2]
exec(open(__file__.rsplit('/', 1)[0] + '/analyze.py').read())
ref={int(k):v for k,v in json.load(open('%s/driver-%s.json' % (OUTDIR, lang))).items()}
REFUSED_CONSTRUCT=re.compile(r'\b(EB0|EBX|EW0|EWX|EM0|EMX|g_E_big|g_E_ubig|g_E_neg64|E_big|E_ubig|E_neg64|g_u\b|union U|g_pu)|g_al32|g_al16c|g_a16')
def refused_construct(e):
    return bool(BITFIELDS.search(e) or REFUSED_CONSTRUCT.search(e))
out=collections.defaultdict(list)
for i,s,e,d in rows:
    fe,g,c=(parse(x) for x in d)
    if fe==g==c or fe[0]!='ok' or i in ref or refused_construct(e): continue
    if g[0]=='rej' and c[0]=='rej': key=('both compilers reject',)
    else:
        rel=[]
        for n,x in (('gcc',g),('clang',c)):
            rel.append(n+':'+(relation(fe,x) if x[0]=='ok' else x[0]))
        key=tuple(rel)
    out[key].append((len(e),e,d))
print(len(rows),'operands;',sum(len(v) for v in out.values()),'differences left after the driver refusals and the refused constructs')
for k,v in sorted(out.items(),key=lambda kv:-len(kv[1])):
    v.sort()
    print(len(v),k)
    shown=collections.Counter()
    for ln,e,d in v:
        sig=(re.sub(r'\{(.*)\} ','\\1 ',d[0]),re.sub(r'\{(.*)\} ','\\1 ',d[1])[:30],re.sub(r'\{(.*)\} ','\\1 ',d[2])[:30])
        if shown[sig]==0 and len(shown)<14:
            print('     ',e,' || '.join(x[:52] for x in sig))
        shown[sig]+=1
    print('      distinct answer patterns:',len(shown))
