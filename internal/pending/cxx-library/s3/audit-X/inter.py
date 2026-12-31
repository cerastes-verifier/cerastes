import re,os,sys
for root in ['/usr/include/c++/16','/usr/lib/llvm-21/include/c++/v1']:
    ty={};ot={};cs={}
    for d,_,fs in os.walk(root):
        if any(x in d for x in ('/pstl','pb_ds','parallel','/debug','/tr1','/tr2','experimental','__cxx03','/python')): continue
        for f in fs:
            p=os.path.join(d,f)
            try: s=open(p,errors='ignore').read()
            except: continue
            s=re.sub(r'//[^\n]*','',s); s=re.sub(r'/\*.*?\*/','',s,flags=re.S)
            for m in re.finditer(r'\bconcept\s+(\w+)\s*=',s): ot.setdefault(m[1],set()).add(f)
            for m in re.finditer(r'template\s*<[^;{}]*?>\s*(?:requires[^;{}]*?)?(?:_LIBCPP\w*\s*)*(?:inline\s+|static\s+|const\s+)*constexpr\s+[\w:<> ]*?\b(\w+)\s*(?:<[^;(){}]*>)?\s*=',s): ot.setdefault(m[1],set()).add(f)
            for m in re.finditer(r'template\s*<[^;{}]*?>\s*(?:requires[^;{}]*?)?(?:_LIBCPP\w*(?:\([^)]*\))?\s*)*(?:struct|class|using)\s+(?:_LIBCPP\w*(?:\([^)]*\))?\s+)*(\w+)',s): ty.setdefault(m[1],set()).add(f)
            for m in re.finditer(r'(?:static\s+const|constexpr|const)\s+[\w:<>& ]*?\b([a-z]\w*)\s*[={;]',s): cs.setdefault(m[1],set()).add(f)
            for m in re.finditer(r'\benum\b[^;{]*\{([^}]*)\}',s):
                for e in re.findall(r'(?:^|,)\s*(\w+)',m[1]): cs.setdefault(e,set()).add(f)
    print(root); 
    pub=lambda n: not n.startswith('_') and not re.search('[A-Z]',n[:1])
    print(' both a type template and a concept/variable template:',{n:(sorted(ty[n])[:2],sorted(ot[n])[:2]) for n in sorted(set(ty)&set(ot)) if pub(n)})
    print(' both a type template and a constant:',{n:(sorted(ty[n])[:2],sorted(cs[n])[:2]) for n in sorted(set(ty)&set(cs)) if pub(n)})
