import re,os,sys,json,collections
sys.path.insert(0,'.')
from cmp import AE
W='/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6'
lst=[l.split() for l in open('list_raw.txt')]
FG_pref=['__cpp_','__STDCPP_','__ARM_']
G_re=re.compile(r'__(MMX|SSE\w*|AVX\w*|FMA|BMI\w*|POPCNT|LZCNT|F16C|AES)__$')
taint=set()
for mode in ('c23','c++20'):
    for l in open(f'taint.{mode}.ext.txt'):
        taint.add(l.split('\t')[0].split('(')[0])
def strip(txt):
    out=[];i=0;n=len(txt);st='code'
    res=[]
    while i<n:
        c=txt[i]
        if txt.startswith('/*',i):
            j=txt.find('*/',i+2); j=n if j<0 else j+2
            res.append(re.sub(r'[^\n]','',txt[i:j])); i=j; continue
        if txt.startswith('//',i):
            j=txt.find('\n',i); j=n if j<0 else j
            i=j; continue
        if c=='"':
            j=i+1
            while j<n and txt[j]!='"' and txt[j]!='\n':
                j+= 2 if txt[j]=='\\' else 1
            res.append('""'); i=j+1; continue
        res.append(c); i+=1
    return ''.join(res)
ident=re.compile(r'[A-Za-z_]\w*')
def scan(path):
    try: txt=open(path,errors='replace').read()
    except: return []
    txt=strip(txt)
    hits=[]
    lines=txt.split('\n')
    for ln,l in enumerate(lines,1):
        m=re.match(r'\s*#\s*(define|undef)\s+(\w+)',l)
        skip=m.group(2) if m else None
        first=True
        for mm in ident.finditer(l):
            x=mm.group(0)
            if skip and x==skip and first and m and mm.start()>=m.start(2): 
                first=False; continue
            kind=None
            if x in AE: kind='listed:'+AE[x]
            elif x in taint: kind='tainted'
            elif any(x.startswith(p) for p in FG_pref) or G_re.match(x): kind='FG'
            if kind: hits.append((ln,x,kind))
    return hits
if __name__=='__main__':
    roots=sys.argv[1:]
    tot=collections.Counter()
    for r in roots:
        for dp,dn,fn in os.walk(r):
            for f in fn:
                if not f.endswith(('.c','.h','.cpp','.cc','.hpp','.inc','.adoc','.hh')): continue
                p=os.path.join(dp,f)
                for ln,x,k in scan(p):
                    print(f"{os.path.relpath(p,W)}:{ln}\t{x}\t{k}")
