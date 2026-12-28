import random,subprocess,sys,os,re
from concurrent.futures import ThreadPoolExecutor
S='/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s1'
P=S+'/auditor-hr2/zm/'; B=S+'/frozen/'+os.environ.get('BIN','h1c')+'/cerastes'; INC=S+'/audit-hr2-wt/include'
open(P+'hz.h','wb').write(b'int zed(void);\n')
for n in ('hd.h','hi.h'): open(P+n,'wb').write(open(S+'/auditor-hr2/k/'+n,'rb').read())
A={e:open(S+'/il-analyst/'+f).read().split('\n')[:-1] if 0 else [x for x in open(S+'/il-analyst/'+f).read().split('\n') if x] for e,f in(('c','pp_c.args'),('cpp','pp_cxx.args'))}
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
H=[b'#pragma pop_macro("N")\n',b'%:pragma pop_macro("N")\n',b' /* " */ # /* \' */ pragma pop_macro("N")\n',b'#\\\npragma pop_macro("N")\n',b'#pragma \\\npop_macro("N") // */\n']

T=[b"0'$'",b"1'\xc3\xa9'",b"0'$",b" /* '",b" /* '",b'0',b'1',b'.5',b'0x',b'1e+',b'1e',b'1p-',b'.',b'..',b'a',b'_',b'$',b'\xc3\xa9',b'\\u00e9',b'\\U000000e9',b'\\N{DIGIT ONE}',b'\\u{e9}',b'\xe2\x80\x99',b'\x80',b"'",b"'",b"'",b'"',b'/*',b'/*',b'*/',b'//',b'R"(',b'u8',b'L',b' ',b'\\',b'\\\n',b'\\ \n',b"''",b'""',b"'\\''",b'\t',b'+',b'-',b'\\x',b'<',b'>']
def bal(b):
    q=None;k=0
    while k<len(b):
        c=b[k:k+1]
        if q:
            if c==b'\\': k+=1
            elif c==q: q=None
        elif c in(b"'",b'"'): q=c
        k+=1
    return b+(q or b'')
def case(i):
    e=r.choice(['c','cpp'])
    j=b''.join(r.choice(T) for _ in range(r.randint(2,7)))
    if r.random()<.6: j=bal(j)
    k=r.random()
    b=(b'#define ZQ0 '+j+b'\n') if k<.8 else (b'#if 0\n'+j+b'\n#endif\n')
    b+=r.choice([b'# /*/\n',b'#/*/ include "hz.h"\n',b'#include /*/\n',b'#if 1 /*/\n',b'# /*/\n',b'#if /*/\n',b'// /*\n',b'',b'#/**/if 1 /*/\n',b'#include "hz.h" /*/\n'])
    b+=r.choice(H+[b'#undef N\n#define N 3\n'])
    if r.random()<.4: b+=r.choice([b'#endif\n',b'# /*/\n',b'// */\n',b'// /*\n',b"// ' */\n",b'#include "hz.h"\n'])
    b+=r.choice([b'',b'# /* x */ ',b'/* x */ ',b'# /**/ ',b'#/* */ /* */ ',b'/**/ # /**/',b'/* */ # /*\n*/ '])
    return e,b
def run(a):
    i,(e,b)=a
    f=P+'z%d_%d.%s'%(seed,i,e)
    open(f,'wb').write(b'#include <cerastes.h>\n#include "hd.h"\n'+(b+b'include "hi.h"\n' if b.rstrip(b' ').endswith(b'*/') and b'#' in b[b.rfind(b'\n#')+1 if b.rfind(b'\n#')>b.rfind(b'\n/') else b.rfind(b'\n/')+1:] and not b.endswith(b'\n') else b+b'#include "hi.h"\n')+b'int cap(void) { return 3; }\n')
    v=subprocess.run([B,'verify',f,'--cerastes_verify_selftest=silicon_timeout'],stdin=subprocess.DEVNULL,capture_output=True)
    o=v.stdout+v.stderr
    acc=b'Silicon did not finish' in o; intern=b'internal error' in o
    p=subprocess.run([B,'--cerastes_preprocess','annotated','cerastes']+A[e]+[f],stdin=subprocess.DEVNULL,capture_output=True).stdout
    m=re.search(rb"ZZQ\s*=\s*([0-9N]+)",p); m=m.group(1).decode() if m else '-'
    cc=''
    if acc:
        for c in('gcc','clang'):
            q=subprocess.run([c,'-E','-std='+('c++20' if e=='cpp' else 'c23'),'-D__CERASTES__=1','-I'+INC,f],stdin=subprocess.DEVNULL,capture_output=True).stdout
            k=re.search(rb"ZZQ\s*=\s*([0-9N]+)",q); cc+=(k.group(1).decode() if k else '-')
    opened=b'/hi.h"' in p; bad=(acc and ((m!='4' or cc!='44') if opened else ('3' in cc or '4' in cc))) or intern
    if b'whether this line' in o:
        L=int(re.search(rb'line (\d+): error #cerastes-unsupported_annotation: whether',o).group(1)); hit=[k+1 for k,x in enumerate(open(f,'rb').read().split(b'\n')) if re.search(rb"[0-9][^\s'\"]*'(\$|[\x80-\xff]|\\[uUN])",x)]; TW.append((bool(hit) and min(hit)<L)); bad=bad or not TW[-1]
    if not bad: os.unlink(f)
    msg=re.search(rb'error #[^:]*: [^\n]{0,60}',o)
    return acc,intern,m,cc,bad,f,(msg.group(0).decode('latin1') if msg else '')
cs=[(i,case(i)) for i in range(cnt)]
from collections import Counter
TW=[]; C=Counter(); M=Counter()
with ThreadPoolExecutor(10) as ex:
    for acc,intern,m,cc,bad,f,msg in ex.map(run,cs):
        C[(('ACC' if m!='-' else 'ACCnoinc') if acc else 'INT' if intern else 'ref',m,cc)]+=1
        if not acc: M[(m,msg[:70])]+=1
        if bad: print('BAD',acc,intern,m,cc,f,msg)
print(C, Counter(TW)); 
for k,v in M.most_common(14): print(v,k)
