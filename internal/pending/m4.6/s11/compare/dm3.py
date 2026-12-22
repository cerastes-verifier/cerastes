import os
from dm import *
import dm
H='#define N(a, b, c, d, ...) d\n#define G(...) N(__VA_ARGS__, 3, 2, 1, 0)\n#define E\n'
defs={'only':('#define F(...) G(0, ## __VA_ARGS__)\n',['F()','F(E)','F(1)']),
 'named_only':('#define F(x...) G(0, ## x)\n',['F()','F(E)']),
 'one':('#define F(a, ...) G(a, ## __VA_ARGS__)\n',['F(0)','F(0,)','F(0, E)','F()','F(,)','F(0,1)']),
 'one_named':('#define F(a, x...) G(a, ## x)\n',['F(0)','F(0,)','F(0, E)']),
 'two':('#define F(a, b, ...) G(a, ## __VA_ARGS__)\n',['F(0,1)','F(0,1,)']),
 'nested':('#define F(...) G(0, ## __VA_ARGS__)\n#define O(...) F(__VA_ARGS__)\n',['O()','O(E)']),
 'obj_comma':('#define F(...) G(0 , /**/ ## /**/ __VA_ARGS__)\n',['F()']),
 'digraph':('#define F(...) G(0 , %:%: __VA_ARGS__)\n',['F()']),
}
for n,(d,uses) in defs.items():
    for i,u in enumerate(uses):
        for l in ('c','cpp'):
            p='%s/v_%s%d.%s'%(dm.D,n,i,l); open(p,'w').write(H+d+'int M_0 = %s;\n'%u)
            cpp=l=='cpp'
            e=norm(edg(p,cpp)[0]); g=norm(native(env['CERASTES_GCC_CXX' if cpp else 'CERASTES_GCC_CC'],p,cpp)[0]); c=norm(native(env['CERASTES_CLANG_CXX' if cpp else 'CERASTES_CLANG_CC'],p,cpp)[0])
            v=['rej' if x is None else x.get('M_0','?') for x in (e,g,c)]
            if len(set(x for x in v if x!='rej'))>1: print('%-10s %-8s %-4s edg=%s gcc=%s clang=%s'%(n,u,l,*v))
