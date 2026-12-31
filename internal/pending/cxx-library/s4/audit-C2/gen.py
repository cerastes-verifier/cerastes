import os,itertools,subprocess,random
S='/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s4'
A=S+'/audit-C'; D=S+'/audit-C2'; C=D+'/cases'
rows=[]; n=0
def put(tag,out,err,named=('','libstdc++','libc++')):
    global n
    n+=1; o=f'{C}/{n}.out'; e=f'{C}/{n}.err'
    open(o,'wb').write(out); open(e,'wb').write(err)
    for k in named: rows.append('\t'.join([tag+('' if not k else ' +'+k),o,e,k]))
R=lambda p: open(p,'rb').read() if os.path.exists(p) else b''
for f in sorted(os.listdir(A+'/ans')):
    if f.endswith('.err'):
        t=f[:-4]; put('ans/'+t,R(f'{A}/ans/{t}.out'),R(f'{A}/ans/{t}.err'))
for f in ['cr','dup15first','good','nl','status7','stdouterr','twice']:
    p=subprocess.run([f'{A}/fake/{f}'],capture_output=True); put('fake/'+f,p.stdout,p.stderr)
FW=b' (framework directory)'
fwdir=(A+'/fw (framework directory)').encode()
macros=[]
for nm in ['_GLIBCXX_USE_CXX11_ABI','_GLIBCXX_DEBUG','_GLIBCXX_DEBUG_PEDANTIC','_GLIBCXX_PARALLEL','_LIBCPP_ABI_VERSION','_LIBCPP_ABI_BOUNDED_ITERATORS','_LIBCPP_ABI_BOUNDED_ITERATORS_IN_STRING','_LIBCPP_ABI_BOUNDED_ITERATORS_IN_VECTOR','_LIBCPP_ABI_BOUNDED_ITERATORS_IN_STD_ARRAY','_LIBCPP_ABI_BOUNDED_UNIQUE_PTR','_LIBCPP_ABI_OPTIMIZED_FUNCTION','_GLIBCXX_RELEASE','_LIBCPP_VERSION']:
    for form in ['',' ',' 0',' 1',' 2',' (1)',' 1L',' 1 ','  1',' 16',' 210108','(x) 1','() 1',' 0x1',' 1 /*c*/',' 1\r']:
        macros.append((nm,form))
for t in ['g16','g15','c21','c21l']:
    out=R(f'{A}/ans/{t}.out'); err=R(f'{A}/ans/{t}.err')
    L=err.split(b'\n'); s=L.index(b'#include <...> search starts here:'); e=L.index(b'End of search list.')
    def pl(tag,X): put(f'{t}/{tag}',out,b'\n'.join(X))
    for i in range(s-1,e+1):
        nm=f'{i-s}'
        pl('del'+nm,L[:i]+L[i+1:]); pl('dup'+nm,L[:i+1]+L[i:]); pl('fwsuffix'+nm,L[:i]+[L[i]+FW]+L[i+1:])
        pl('cr'+nm,L[:i]+[L[i]+b'\r']+L[i+1:]); pl('blank'+nm,L[:i]+[L[i]+b' ']+L[i+1:]); pl('lead'+nm,L[:i]+[b' '+L[i]]+L[i+1:])
        if i<e: pl('swap'+nm,L[:i]+[L[i+1],L[i]]+L[i+2:])
        for k,ins in {'fwplain':b' /System/Library/Frameworks'+FW,'fwreal':b' '+fwdir,'gone':b' /nonexistent/x','empty':b' ','emptyline':b'','incl':b' /usr/include','tmp':b' /tmp','fwonly':FW,'hmap':b' /x.hmap (headermap)'}.items():
            pl(f'ins-{k}@{nm}',L[:i+1]+[ins]+L[i+1:])
            pl(f'ins2-{k}@{nm}',L[:i+1]+[ins,ins]+L[i+1:])
    ol=out.split(b'\n')
    for nm,form in macros:
        line=('#define '+nm+form).encode(); base=[l for l in ol if not (l.startswith(b'#define '+nm.encode()+b' '))]
        put(f'{t}/set {nm}{form!r}',b'\n'.join([line]+base),err)           # replaced
        put(f'{t}/addfirst {nm}{form!r}',b'\n'.join([line]+ol),err)
        put(f'{t}/addlast {nm}{form!r}',b'\n'.join(ol[:-1]+[line,b'']),err)
        put(f'{t}/none {nm}',b'\n'.join(base),err)
open(D+'/cases.tsv','w').write('\n'.join(rows)+'\n'); print(len(rows))
