import re,subprocess,sys
D=sys.argv[1]; lib=sys.argv[2]
out=subprocess.run(["clang++-21","-std=c++20","-stdlib="+lib,"-fsyntax-only","-Xclang","-ast-dump","-fno-color-diagnostics",D+"/all.cpp"],capture_output=True,text=True).stdout
const=set(); sfun=set(); mfun=set()
stack=[]
for line in out.splitlines():
    m=re.match(r'^([| `-]*)(\w+Decl) 0x',line)
    if not m: continue
    depth=len(m.group(1))//2; kind=m.group(2)
    while stack and stack[-1][0]>=depth: stack.pop()
    par=stack[-1][1] if stack else ''
    stack.append((depth,kind))
    nm=re.search(r"([A-Za-z_]\w*) '",line)
    if not nm: continue
    n=nm.group(1)
    if kind=='EnumConstantDecl': const.add(n)
    elif kind=='VarDecl' and par in('CXXRecordDecl','ClassTemplateSpecializationDecl','ClassTemplatePartialSpecializationDecl'): const.add(n)
    elif kind=='VarDecl' and par in('NamespaceDecl','TranslationUnitDecl','LinkageSpecDecl','VarTemplateDecl') and (' constexpr' in line or "'const " in line): const.add(n)
    elif kind=='CXXMethodDecl' and 'operator' not in line:
        (sfun if re.search(r"' static",line) else mfun).add(n)
for k,v in(('const',const),('sfun',sfun)): open(f'{D}/{k}.{lib}','w').write('\n'.join(sorted(v)))
hdr=open(D+'/all.cpp').read()
import os
kw=set("compl and or not xor".split())
for k,v,form in(('const',const,'app::%s*'),('sfun',sfun,'int(app::%s())')):
    L=[n for n in sorted(v) if n not in kw]
    p=f'{D}/scan_{k}_{lib.replace("+","x")}.cpp'
    with open(p,'w') as f:
        f.write(hdr+'#include <cerastes.h>\nnamespace app {\n'+'\n'.join(f'#ifndef {n}\nstruct {n} {{ int x; }};\n#endif' for n in L)+'\n}\n')
        for i,n in enumerate(L):
            t=form%n
            f.write(f'#ifndef {n}\ntypedef std::remove_const_t<{t}> tt{i}; /*N {n}*/\n#endif\n')
        f.write('int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return 1; }\n')
    r=subprocess.run([sys.argv[3],"verify","--stdlib="+lib,"--cerastes_verify_selftest=silicon_timeout",p],capture_output=True,text=True)
    txt=r.stdout+r.stderr
    src=open(p).read().splitlines()
    ref=set(int(x) for x in re.findall(r'line (\d+): error #cerastes-unsupported_expression: a template arg',txt))
    ok=[re.search(r'/\*N (\w+)\*/',l).group(1) for i,l in enumerate(src,1) if '/*N ' in l and i not in ref]
    other=[l for l in txt.splitlines() if 'error' in l and '0084 C9' not in l][:4]
    print(lib,k,'names',len(L),'refused',len(ref),'NOT refused',len(ok),'|',' '.join(ok)[:3000]); print('   other:',[o[-200:] for o in other])
