import re,os,sys
P=os.path.join(os.path.dirname(os.path.abspath(__file__)),'g'); os.system(f'rm -rf {P}/vl; mkdir -p {P}/vl')
V=sys.argv[1]; n=0
for h in ('stdlib','string'):
    t=open(f'{V}/{h}.h').read(); t=re.sub(r'//[^\n]*|/\*.*?\*/','',t,flags=re.S)
    seen=set()
    for m in re.finditer(r'^([A-Za-z_][\w \*]*?[\s\*])((?:vlibc_)?[a-z_0-9]+)\(((?:[^()]|\([^()]*\))*)\)',t,flags=re.M):
        r,f,a=m.groups()
        if f in seen or 'define' in r: continue
        seen.add(f)
        a=re.sub(r'\s*CERASTES_[A-Z_]+(\([^)]*\))?','',a); r=re.sub(r'CERASTES_[A-Z_]+(\([^)]*\))?\s*','',r)
        proto=f'{r}{f}({a});'
        for form in ('hdr','src','hdr0'):
            d=f'{P}/vl/{h}-{f}-{form}'; os.makedirs(d); n+=1
            inc=f'#include <vlibc/{h}.h>\n'
            if form=='hdr': H=inc+proto+'\nint use(int k);\n'; C='#include "h.h"\nint use(int k) { return k; }\n'
            elif form=='src': H='int use(int k);\n'; C='#include "h.h"\n'+inc+proto+'\nint use(int k) { return k; }\n'
            else: H='#include <stddef.h>\n'+proto+'\nint use(int k);\n'; C='#include "h.h"\n'+inc+'int use(int k) { return k; }\n'
            open(d+'/h.h','w').write(H); open(d+'/a.c','w').write(C)
print(n, sorted(seen) if 'seen' in dir() else '')
