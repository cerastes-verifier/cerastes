import sys,subprocess,re
A,lang=sys.argv[1],sys.argv[2]
src0=open(f"{A}/mem/gen.py").read()
hdr="cpuid.h immintrin.h x86intrin.h unwind.h stdatomic.h stdckdint.h stdcountof.h stddef.h stdarg.h limits.h float.h stdint.h iso646.h stdalign.h stdbool.h stdnoreturn.h mm_malloc.h cet.h varargs.h sanitizer/common_interface_defs.h sanitizer/asan_interface.h".split()
if lang=="c": hdr+=["stdatomic.h","stdbit.h","stdckdint.h"]
ext,std="cpp" if lang=="c++" else "c","c++20" if lang=="c++" else "c23"
gx,cl=("g++-16","clang++-21") if lang=="c++" else ("gcc-16","clang-21")
def ok(h):
    open(f"{A}/ch2/h.{ext}","w").write(f"#include <{h}>\n")
    return all(subprocess.run([c,f"-std={std}","-fsyntax-only",f"{A}/ch2/h.{ext}"],capture_output=True).returncode==0 for c in (gx,cl))
hdr=[h for h in dict.fromkeys(hdr) if ok(h)]
inc="".join(f"#include <{h}>\n" for h in hdr)
open(f"{A}/ch2/h.{ext}","w").write(inc)
def macs(c):
    t=subprocess.run([c,f"-std={std}","-dM","-E",f"{A}/ch2/h.{ext}"],capture_output=True,text=True).stdout
    return {m.group(1):m.group(2) for m in re.finditer(r"^#define (\w+) (\S.*)$",t,re.M)}
g,c=macs(gx),macs(cl)
N=sorted(set(g)&set(c))
base=inc.count("\n")
def run(cmd,lines):
    p=f"{A}/ch2/t.{ext}";open(p,"w").write(inc+"".join(l+"\n" for l in lines))
    r=subprocess.run(cmd+[p],capture_output=True,text=True);out={}
    for m in re.finditer(r"/t\.\w+:(\d+):\d+: error: (.*)|/t\.\w+\", line (\d+): (?:catastrophic )?error[^:]*: (.*)",r.stdout+r.stderr):
        out.setdefault(int(m.group(1) or m.group(3))-base-1,m.group(2) or m.group(4))
    return out
G=[gx,f"-std={std}","-fsyntax-only","-w","-fmax-errors=0"];C=[cl,f"-std={std}","-fsyntax-only","-w","-ferror-limit=0"]
if lang=="c": key=lambda m:f"(_Generic(({m}), int: 1, unsigned: 2, long: 3, unsigned long: 4, long long: 5, unsigned long long: 6, char: 7, signed char: 8, unsigned char: 9, short: 10, unsigned short: 11, bool: 12, float: 13, double: 14, long double: 15, char *: 16, void *: 17, default: 18)*100+sizeof({m}))"
else:
    key=lambda m:f"(sizeof({m})*4+__is_same(decltype(({m})+0),long)*1+__is_same(decltype(({m})+0),long long)*2+__is_same(decltype(({m})+0),unsigned)*3)"
first=[f"enum {{ q{i} = sizeof({m}) }};" for i,m in enumerate(N)]
b1=run(G,first);b2=run(C,first)
M=[m for i,m in enumerate(N) if i not in b1 and i not in b2]
def printed(cc):
    p=f"{A}/ch2/p.{ext}";bad=set();MM=M
    k=run([cc,f"-std={std}","-fsyntax-only","-w"]+(["-fmax-errors=0"] if "g" in cc[:1] else ["-ferror-limit=0"]),[f"enum {{ q{i} = {key(m)} }};" for i,m in enumerate(M)])
    ms=[m for i,m in enumerate(M) if i not in k]
    v=run([cc,f"-std={std}","-fsyntax-only","-w"]+(["-fmax-errors=0"] if "g" in cc[:1] else ["-ferror-limit=0"]),[f"static_assert((unsigned long long)({m}) + 1 != 0 || true); enum {{ r{i} = (({m}) == ({m})) }};" for i,m in enumerate(ms)])
    out="#include <stdio.h>\nint main(){\n"+"".join(f'printf("%s %llu %llu\\n","{m}",(unsigned long long)({key(m)}),{f"(unsigned long long)({m})" if i not in v else "0ULL"});\n' for i,m in enumerate(ms))+"}\n"
    open(p,"w").write(inc+out)
    r=subprocess.run([cc,f"-std={std}","-w","-o",f"{A}/ch2/p",p],capture_output=True,text=True)
    if r.returncode: print(cc,r.stderr[:600]); return {}
    return {l.split()[0]:tuple(l.split()[1:]) for l in subprocess.run([f"{A}/ch2/p"],capture_output=True,text=True).stdout.splitlines()}
a,b=printed(gx),printed(cl)
both=[m for m in M if m in a and m in b]
d=[m for m in both if a[m]!=b[m]]
print(lang,len(hdr),"headers",len(N),"macros",len(both),"compared; differ:",len(d))
print([(m,a[m],b[m]) for m in d])
same=[m for m in both if a[m]==b[m]]
bad={}
for o in range(0,len(same),700):
    part=same[o:o+700]
    for q,m in run([f"{A}/fe.sh.nw"],[f"static_assert({key(m)}=={a[m][0]});" for m in part]).items():
        if 0<=q<len(part): bad[part[q]]=m
print("front end differs:",len(bad),[(m,x[:70]) for m,x in list(bad.items())[:30]])
