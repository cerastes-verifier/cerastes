from dm import *
import os
H='#define N(a, b, c, d, ...) d\n#define G(...) N(__VA_ARGS__, 3, 2, 1, 0)\n#define E\n'
# 1. once / include_next / import
os.makedirs(D+'/i1',exist_ok=True); os.makedirs(D+'/i2',exist_ok=True)
body='#pragma once\n#ifdef G1\n#define TWICE 1\n#else\n#define G1\n#endif\n'
for f in ('o1.h','o2.h'): open(D+'/'+f,'w').write(body)
body2='#pragma once\n#ifdef G2\n#define TWICE 1\n#else\n#define G2\n#endif\n'
for f in ('p1.h','p2.h'): open(D+'/'+f,'w').write(body2)
os.utime(D+'/p1.h',(1000,1000)); os.utime(D+'/p2.h',(2000,2000)); os.utime(D+'/o1.h',(1000,1000)); os.utime(D+'/o2.h',(1000,1000))
for f in ('ln.h',):
    try: os.symlink('o1.h',D+'/'+f)
    except FileExistsError: pass
try: os.link(D+'/o1.h',D+'/hl.h')
except FileExistsError: pass
tail='#ifdef TWICE\nint M_0 = 2;\n#else\nint M_0 = 1;\n#endif\n'
cases={
 'once_copy_same_mtime':'#include "o1.h"\n#include "o2.h"\n'+tail,
 'once_copy_diff_mtime':'#include "p1.h"\n#include "p2.h"\n'+tail,
 'once_symlink':'#include "o1.h"\n#include "ln.h"\n'+tail,
 'once_hardlink':'#include "o1.h"\n#include "hl.h"\n'+tail,
 'once_dotpath':'#include "o1.h"\n#include "./o1.h"\n'+tail,
 'once_pragma_op':'#include "o1.h"\n#include "o1.h"\n'+tail,
}
plain='#ifdef G3\n#define TWICE 1\n#else\n#define G3\n#endif\n'
for f in ('q1.h','q2.h'): open(D+'/'+f,'w').write(plain)
os.utime(D+'/q1.h',(1000,1000)); os.utime(D+'/q2.h',(1000,1000))
cases.update({
 'import_twice':'#import "q1.h"\n#import "q1.h"\n'+tail,
 'import_copy':'#import "q1.h"\n#import "q2.h"\n'+tail,
 'import_then_include':'#import "q1.h"\n#include "q1.h"\n'+tail,
 'include_then_import':'#include "q1.h"\n#import "q1.h"\n'+tail,
})
open(D+'/w.h','w').write('#pragma once extra\n'+plain)
cases['once_extra']='#include "w.h"\n#include "w.h"\n'+tail
open(D+'/i.h','w').write('#ifdef __INCLUDE_LEVEL__\n#endif\n#pragma GCC system_header\n')
open(D+'/i1/n.h','w').write('#define FIRST 1\n#include_next <n.h>\n')
open(D+'/i2/n.h','w').write('#define SECOND 1\n')
open(D+'/n.h','w').write('#define LOCAL 1\n')
open(D+'/m.h','w').write('#include_next "m.h"\n#define MHERE 1\n')
open(D+'/i1/m.h','w').write('#define M1 1\n')
open(D+'/i1/k.h','w').write('#include_next "n.h"\n')
def t3(name,text,flags):
    # with -I directories: EDG, gcc, clang
    for l in ('c','cpp'):
        cpp=l=='cpp'; p='%s/%s.%s'%(D,name,l); open(p,'w').write(text)
        inc=env['EDG_CLANG_INCL_SCRAPE' if cpp else 'EDG_CLANG_CINCL_SCRAPE'].split(':')
        out=D+'/o.int.c'
        if os.path.exists(out): os.unlink(out)
        r=run([env['CPFE'],'--clang_version='+env['EDG_CLANG_VER_SCRAPE']]+['--sys_include='+d for d in inc]+['--c++20' if cpp else '--c23','--gen_c_file_name='+out]+['-I'+D+'/'+d for d in flags]+[p],env=dict(os.environ,EDG_BASE=env['EDG_BASE']))
        e=None if r.returncode or not os.path.exists(out) else dict(re.findall(r'\bint ([MR]_\w+) = ([^;]*);',open(out).read()))
        v=[e]
        for cc in ('CERASTES_GCC','CERASTES_CLANG'):
            r=run([env[cc+('_CXX' if cpp else '_CC')],'-std=c++20' if cpp else '-std=c23','-S','-o','-']+['-I'+D+'/'+d for d in flags]+[p])
            v.append(None if r.returncode else dict((m.group(1),'0' if m.group(2)=='zero' else m.group(3)) for m in re.finditer(r'^([MR]_\w+):\n\s*\.(long|zero)\s+(-?\d+)',r.stdout.decode(),re.M)))
        flag='DIFF' if e is not None and any(x is not None and x!=e for x in v[1:]) else 'same'
        print(flag,name,l,'edg',e,'gcc',v[1],'clang',v[2])
for n,t in cases.items(): t3(n,t,[])
marks=''.join('#ifdef %s\nint M_%d = 1;\n#endif\n'%(m,i) for i,m in enumerate(['FIRST','SECOND','LOCAL','MHERE','M1']))
t3('next1','#include <n.h>\n'+marks,['i1','i2'])
t3('next2','#include "n.h"\n'+marks,['i1','i2'])
t3('next3','#include "m.h"\n'+marks,['i1','i2'])
t3('next4','#include <k.h>\n'+marks,['i1','i2'])
t3('next5','#include_next <n.h>\n'+marks,['i1','i2'])
t3('next6','#include_next "n.h"\n'+marks,['i1','i2'])
