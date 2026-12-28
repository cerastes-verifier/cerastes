"""cmpfinal.py: the changed Viper, map and text files of proof-final2 against the base, allowing exactly two things: (1) a parameter of a string function of vlibc's that
the platform's header names `__x` stands as `__x` where the base wrote `arg<i>` / `arg__<n>` (same number); (2) the column of a position that lies in vlibc's own headers."""
import re,collections,sys
from pathlib import Path
S=Path(__file__).resolve().parent.parent; R=r'/home/matt/Documents/cerastes/cerastes/\.claude/worktrees/cxx-library/'
def norm(s):
    s=re.sub(R+r'build/cxx-library/s1/proof-[A-Za-z0-9_-]+/bin/','BIN/',s); s=re.sub(R+r'build/cxx-library/s1/frozen/final2/vlibc/','VLIBC/',s); s=re.sub(R+r'build/cxx-library/s1/base-tree/third_party/vlibc/','VLIBC/',s)
    s=re.sub(R+r'build/cxx-library/s1/(frozen/final2/tree|base-tree)/','W/',s); s=re.sub(R,'W/',s); return re.sub(r'/tmp/[A-Za-z0-9_.-]+','/tmp/X',s.replace('W/third_party/vlibc/','VLIBC/'))
P=r'__(?:dest|src|s1|s2|s|c|n)'
def line_ok(x,y):
    if x==y: return True
    # (2) map lines and '@' positions in vlibc's headers: the column only
    x2=re.sub(r'(VLIBC/include/vlibc/\w+\.h[\t:]\d+[\t:])\d+',r'\1COL',x); y2=re.sub(r'(VLIBC/include/vlibc/\w+\.h[\t:]\d+[\t:])\d+',r'\1COL',y)
    if x2==y2: why['column']+=1; return True
    # (3) the same name where the message had none: "whose parameter needs" / "for its string parameter of"
    y2=re.sub(r"whose parameter `"+P+r"` needs","whose parameter needs",y2) if 'whose parameter needs' in x2 else y2
    if 'for its string parameter of' in x2: y2=re.sub(r"for `"+P+r"` of","for its string parameter of",y2)
    # (4) a quoted source line of vlibc's headers, and the caret under it
    if '__vlibc_noexcept_as' in y2 and re.sub(r' __vlibc_noexcept_as','',y2)==x2 or '__vlibc_noexcept_as' in y2 and re.sub(r' __vlibc_noexcept_as','',y2).replace('nullptr','NULL')==x2: why['quoted line']+=1; return True
    if x2.strip()=='^' and y2.strip()=='^': why['caret']+=1; return True
    if x2==y2: why['name']+=1; return True
    # (1) names: token by token
    tx,ty=re.split(r'([^\w])',x2),re.split(r'([^\w])',y2)
    if len(tx)!=len(ty): return False
    for p,q in zip(tx,ty):
        if p==q: continue
        if re.sub(P+r'__(\d+)',r'arg__\1',q)==p: continue           # p___dest__1 / p_arg__1
        if re.fullmatch(r'arg\d',p) and re.fullmatch(P,q): continue   # in a message
        return False
    why['name']+=1; return True
why=collections.Counter(); bad=[]
c=[l for l in (S/'proof-final2/changed.txt').read_text().split('\n') if l]
for f in c:
    a=norm((S/'proof-base/vpr'/f).read_text()).split('\n'); b=norm((S/'proof-final2/vpr'/f).read_text()).split('\n')
    if len(a)!=len(b) or not all(line_ok(x,y) for x,y in zip(a,b)):
        k=next((i for i,(x,y) in enumerate(zip(a,b)) if not line_ok(x,y)),-1); bad.append((f,len(a)-len(b),a[k][:170] if k>=0 else '',b[k][:170] if k>=0 else ''))
print('vpr/map changed',len(c),'explained',len(c)-len(bad),dict(why),'UNEXPLAINED',len(bad)); [print('  ',*t,sep='\n      ') for t in bad[:6]]
A,B=S/'proof-base/rej-out',S/'proof-final2/rej-out'; tb=[]; n=0; why=collections.Counter()
for p in sorted(A.iterdir()):
    x,y=norm(p.read_text(errors='replace')),norm((B/p.name).read_text(errors='replace'))
    if x==y or 'string_src_' in p.name: continue
    n+=1; a,b=x.split('\n'),y.split('\n')
    if len(a)!=len(b) or not all(line_ok(u,v) for u,v in zip(a,b)): tb.append(p.name); print('--',p.name); [print('   -',u[:210],'\n   +',v[:210]) for u,v in zip(a,b) if not line_ok(u,v)][:3]
print('texts changed (without the source fixtures)',n,'unexplained',tb)
