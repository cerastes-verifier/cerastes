import random,subprocess,sys,os,re
from concurrent.futures import ThreadPoolExecutor
S='/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s1'
P=S+'/auditor-hr2/zd/'; B=S+'/frozen/h1c/cerastes'; INC=S+'/audit-hr2-wt/include'
for n in ('hd.h','hi.h'): open(P+n,'wb').write(open(S+'/auditor-hr2/k/'+n,'rb').read())
A={e:open(S+'/il-analyst/'+f).read().split('\n')[:-1] if 0 else [x for x in open(S+'/il-analyst/'+f).read().split('\n') if x] for e,f in(('c','pp_c.args'),('cpp','pp_cxx.args'))}
TAIL=b')\n'
seed=int(sys.argv[1]); cnt=int(sys.argv[2]); r=random.Random(seed)
lit=[b"'/*'",b'"/*"',b"'\"'",b'"\'"',b"'\\''",b'"\\""',b'"\\\\"',b"'//'",b'"//"',b'R"(/*)"',b'R"(")"',b'R"x()")x"',b'R"("/*")"',b"L'/*'",b'u8"/*"',b'LR"("/*)"',b'xR"("',b'"*/"',b"'*/'",b'R"(\n)"',b'R"(\\\n)"',b'R"(\\\n)"/*)"',b'"a\\\nb"',b"1'000",b"1'0'0",b"0x1'f",b'1e+1',b'.5e-3',b'$',b'\xc3\xa9',b'a$b',b'"\xc3\xa9"',b"'\xc3\xa9'",b'/**/',b'/* \' */',b'/* " */',b'/* R"( */',b'/* \n */',b'/* // */',b'/*\\\n*/',b'/\\\n* c *\\\n/',b'/\\ \n* c */',b'x',b'+',b'(',b')',b'##x',b'\\',b'\\n',b'<:',b'%:%:x',b'??/',b"0'$'",b"0 '$'",b'1R',b'R',b'u8',b'L',b'\t',b'\f',b'\v',b' ']
sp=[b'',b' ',b'\t',b'\f',b'/**/',b'\\\n',b'\\ \n',b'/*\n*/']
def junk(k): return b''.join(r.choice(lit)+r.choice([b'',b' ',b'']) for _ in range(r.randint(1,k)))
def line(i):
    t=r.randint(0,9)
    if t<=3: return r.choice(sp)+b'#'+r.choice(sp)+b'define ZQ%d '%i+junk(5)+b'\n'
    if t==4: return b'// '+junk(3)+r.choice([b'',b' \\',b' \\ ',b'*/'])+b'\n'
    if t==5: return b'/* '+r.choice([b"'",b'"',b'R"(',b'//',b'#'])+r.choice([b'\n',b'\\\n',b''])+b' */'+r.choice([b'\n',b'// "\n',b' '])
    if t==6: return b'#if 0\n'+junk(4)+b'\n'+r.choice([b'#endif',b'#else\n#endif // \'',b'#elif 0\n'+junk(2)+b'\n#endif'])+b'\n'
    if t==7: return b'#if 1 '+r.choice([b'/* \' */',b'// "',b'',b'/*\n*/',b'&& \\\n 1',b"&& '\"'",b"&& '/*'"])+b'\n#endif\n'
    if t==8: return b'#pragma GCC diagnostic ignored "-Wunused"'+r.choice([b'',b' // \'',b' /* " */'])+b'\n'
    return b'\n'
H=[b'DROP(\n',b'DROP /* " */ (\n',b'#if 1 \\\n && 1\nDROP(\n#endif\n',b'#if 1 /* \n*/\nDROP(\n#endif\n'] or [b'',b'%:pragma pop_macro("N")\n',b' /* " */ # /* \' */ pragma pop_macro("N")\n',b'#\\\npragma pop_macro("N")\n',b'#pragma \\\npop_macro("N") // */\n']
def case(i):
    e=r.choice(['c','cpp'])
    b=b''.join(line(k) for k in range(r.randint(1,3)))+r.choice(H)+b''.join(line(k+5) for k in range(r.randint(0,2)))
    if r.random()<.4: b+=r.choice([b'// */\n',b'// )"\n',b"// '\n",b'// */ )"\n'])
    return e,b
def run(a):
    i,(e,b)=a
    f=P+'z%d_%d.%s'%(seed,i,e)
    open(f,'wb').write(b'#include <cerastes.h>\n#include "hd.h"\n#define DROP(x) LIVE\n'+b+b'#include "hi.h"\n'+TAIL+b'int cap(void) { return 4; }\n')
    g=f.replace('/z%d_'%seed,'/v%d_'%seed); t=open(f,'rb').read().replace(b'DROP(x) LIVE',b'DROP(x)'); t=t if r'x' else t; open(g,'wb').write(t)
    v=subprocess.run([B,'verify',g,'--cerastes_verify_selftest=silicon_timeout'],stdin=subprocess.DEVNULL,capture_output=True)
    o=v.stdout+v.stderr
    acc=b'Silicon did not finish' in o; intern=b'internal error' in o
    p=subprocess.run([B,'--cerastes_preprocess','annotated','cerastes']+A[e]+[f],stdin=subprocess.DEVNULL,capture_output=True).stdout
    m=re.search(rb"ZZQ\s*=\s*([0-9N]+)",p); m=m.group(1).decode() if m else '-'
    cc=''
    if acc:
        for c in('gcc','clang'):
            q=subprocess.run([c,'-E','-std='+('c++20' if e=='cpp' else 'c23'),'-D__CERASTES__=1','-I'+INC,f],stdin=subprocess.DEVNULL,capture_output=True).stdout
            k=re.search(rb"ZZQ\s*=\s*([0-9N]+)",q); cc+=(k.group(1).decode() if k else '-')
    live=re.search(rb'(?<!x\) )\bLIVE\b',p) is not None; m=m+('L' if live else ''); bad=(acc and live) or intern
    if not bad: os.unlink(f); os.unlink(g)
    msg=re.search(rb'error #[^:]*: [^\n]{0,60}',o)
    return acc,intern,m,cc,bad,f,(msg.group(0).decode('latin1') if msg else '')
cs=[(i,case(i)) for i in range(cnt)]
from collections import Counter
C=Counter(); M=Counter()
with ThreadPoolExecutor(10) as ex:
    for acc,intern,m,cc,bad,f,msg in ex.map(run,cs):
        C[('ACC' if acc else 'INT' if intern else 'ref',m,cc)]+=1
        if not acc: M[(m,msg[:70])]+=1
        if bad: print('BAD',acc,intern,m,cc,f,msg)
print(C); 
for k,v in M.most_common(14): print(v,k)
