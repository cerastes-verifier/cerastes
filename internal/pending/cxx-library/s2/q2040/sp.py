import collections,re,sys
from common import *
R=[l.rstrip('\n').split('\t') for l in open(WORK/'spelling.tsv')]
# name, header, fe, cc, fn, facts, fe text, cc text
CLANG={'clang.c','clang.s16','clang.s15','clang.libcxx'}
g=[r for r in R if r[3] not in CLANG]; c=[r for r in R if r[3] in CLANG]
for label,rows in (('gcc C',[r for r in R if r[3] in ('gcc16.c','gcc15.c')]),('g++',[r for r in R if r[3] in ('gxx.s16','gxx.s15')]),('clang (C and C++)',c)):
    d={}
    for r in rows: d.setdefault(r[0],set()).update(r[5].split(','))
    paste={n for n,f in d.items() if f&{'first','last'}}
    tok={n for n,f in d.items() if 'tokens' in f}
    space={n for n,f in d.items() if f=={'space'}}
    print(label,'names',len(d),'first/last differ',len(paste),'tokens differ',len(tok),'space only',len(space),'empty',sorted(n for n,f in d.items() if 'empty' in f)[:10],'commas',sorted(n for n,f in d.items() if 'commas' in f),'paren',len([n for n,f in d.items() if 'paren' in f]))
d={}
for r in R:
    if r[3] not in CLANG: d.setdefault(r[0],(r[1],r[6],r[7],r[5]))
def fam(n,h):
    if re.match(r'(U?INT\w*_C)$',n): return 'INT*_C macros'
    if re.match(r'(PRI|SCN)',n): return 'inttypes PRI*/SCN*'
    if re.match(r'(FLT|DBL|LDBL|DECIMAL|DEC\d*)_',n) or n.startswith('FLT') : return 'float.h'
    if re.match(r'(U?INT|SIZE|PTRDIFF|WCHAR|WINT|SIG_ATOMIC|CHAR|SCHAR|UCHAR|SHRT|USHRT|LONG|ULONG|LLONG|ULLONG|MB_LEN|BOOL_WIDTH|LONG_BIT|WORD_BIT|SSIZE).*(MAX|MIN|WIDTH|BIT)',n): return 'limits/stdint'
    if n.startswith('_MM'): return 'intrinsic'
    if h in ('tgmath.h',): return 'tgmath'
    if h in ('math.h',): return 'math.h'
    if h=='stdatomic.h': return 'stdatomic'
    return 'other'
F=collections.defaultdict(list)
for n,(h,a,b,f) in d.items():
    if 'first' in f or 'last' in f or 'tokens' in f: F[fam(n,h)].append((n,f))
    else: F['space-only:'+fam(n,h)].append((n,f))
for k in sorted(F):
    v=F[k]; print(f'  {k}: {len(v)} (paste-visible {sum(1 for n,f in v if "first" in f or "last" in f)}):', ' '.join(n for n,f in sorted(v))[:900])

from dump import TOKEN
def strip(t):
    while len(t)>1 and t[0]=='(' and t[-1]==')':
        d=0
        for i,x in enumerate(t):
            d+= x=='('
            d-= x==')'
            if d==0 and i<len(t)-1: return t
        t=t[1:-1]
    return t
print('--- paste visible after stripping outer parentheses, per compiler group')
for label,sel in (('gcc',lambda cc: cc not in CLANG),('clang',lambda cc: cc in CLANG)):
    s={}; no={}
    for r in R:
        if sel(r[3]):
            a,b=strip(TOKEN.findall(r[6])),strip(TOKEN.findall(r[7]))
            (s if (a[:1]!=b[:1] or a[-1:]!=b[-1:]) else no)[r[0]]=r
    ordinary=lambda n:not (n.startswith(('atomic_','kill_','_MM','M_')) or n in TG)
    TG=set()
    for r in R:
        if r[1]=='tgmath.h': TG.add(r[0])
    print(label,'paste-visible',len(s),'ordinary (without tgmath, atomic_*, M_*):',len([n for n in s if ordinary(n)]))
    print('  ',' '.join(sorted(n for n in s if ordinary(n))))
    print(label,'differ but only # sees (ordinary):',' '.join(sorted(n for n in no if n not in s and ordinary(n))))
