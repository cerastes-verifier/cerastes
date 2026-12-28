import re,sys,os,glob
T='/tmp/claude-1000/s/969051992920/scratchpad/ur'
srcdir=sys.argv[1]
def methods(p):
    if not os.path.exists(p): return None
    d={};cur='<head>';buf=[]
    for l in open(p):
        m=re.match(r'^(method|function|predicate|domain) (\w+)',l)
        if m:
            d[cur]=d.get(cur,'')+''.join(buf);buf=[];cur=m.group(1)+' '+m.group(2)
        buf.append(l)
    d[cur]=d.get(cur,'')+''.join(buf)
    return d
def written(src):
    s=open(src).read()
    s=re.sub(r'//[^\n]*','',s); s=re.sub(r'/\*.*?\*/','',s,flags=re.S)
    s=re.sub(r'^#.*(\\\n.*)*$','',s,flags=re.M)
    out={}
    i=0;depth=0;start=0
    last=0
    while i<len(s):
        c=s[i]
        if c=='{':
            if depth==0: start=i
            depth+=1
        elif c=='}':
            depth-=1
            if depth==0:
                head=s[last:start];body=s[start:i+1];last=i+1
                m=[x for x in re.findall(r'(\w+)\s*\(',head) if not x.startswith(('CERASTES','cerastes'))]
                if m: out[m[0]]=(bool(re.search(r'(CERASTES_(UN)?FOLD|cerastes::(un)?fold)\s*\(\s*cerastes(_|::)owns_block|PAIR\(',body)),body)
        i+=1
    return out
n=0;same=0;kept=0;removed=0;bad=[];status=[]
for v2 in sorted(glob.glob(T+'/out/u2/*.txt')):
    k=os.path.basename(v2)[:-4]
    f=re.sub(r'\.(c23|c\+\+20)$','',k)
    if not os.path.exists(srcdir+'/'+f): continue
    t={b:open(f'{T}/out/{b}/{k}.txt').read().replace(f'/{b}/','/X/') for b in('w0','u1','u2')}
    if not(t['w0']==t['u2']): status.append((k,t['w0'][-160:],t['u2'][-300:]))
    if t['u1']!=t['u2']: status.append((k,'u1:',t['u1'][-200:],t['u2'][-200:]))
    m={b:methods(f'{T}/out/{b}/{k}.vpr') for b in('w0','u1','u2')}
    if any(x is None for x in m.values()): continue
    w=written(srcdir+'/'+f)
    for name in m['u2']:
        n+=1
        a,b,c=(m[x].get(name) for x in('w0','u1','u2'))
        if a==b==c: same+=1; continue
        fn=name.split(' ')[1]
        ww=[v[0] for g,v in w.items() if fn==g or fn=='m_'+g or fn=='f_'+g or re.fullmatch(r'\w*?_?'+re.escape(g)+r'(__\w+)?',fn)]
        hw=any(ww) if ww else None
        if c==b and hw is True: kept+=1
        elif c==a and hw is False: removed+=1
        else: bad.append((k,name,'u2==u1' if c==b else 'u2==w0' if c==a else 'NEITHER',hw))
print('methods',n,'same in all',same,'kept with written',kept,'removed without',removed)
print('bad',len(bad));[print(x) for x in bad[:60]]
print('status differs',len(status));[print(x) for x in status[:30]]
