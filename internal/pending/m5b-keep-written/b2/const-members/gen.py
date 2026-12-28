import subprocess,sys,re,os
A=sys.argv[1]
decl='''struct I { int q; const int cq; };
struct S { int m; const int cm; int a[2]; const int ca[2]; struct I in; const struct I cin; int *pm; const int *pcm; int *const cpm; volatile int vm; struct I ia[2]; const struct I cia[2]; };
struct T { int t0; struct { int an; const int acn; }; const struct { int can; int caa[2]; }; struct { const struct { int deep; }; }; };
union U { int um; const int ucm; };
typedef int A3[3];
typedef const int CI;
typedef struct S const CS;
extern int n; extern const int k; extern const int *gp; extern int *const cp; extern const int *const ccp; extern const int ka[3]; extern const A3 ta; extern const A3 *pta; extern A3 *pa;
extern const int kk[2][2]; extern const int (*pka)[3]; extern const int **ppc; extern int *const *pcp; extern volatile int vi; extern volatile int *pvi; extern const volatile int cvi;
extern struct S s; extern const struct S cs; extern struct S *ps; extern const struct S *pcs; extern struct S as[2]; extern const struct S cas[2]; extern CS *pcs2; extern struct S *const cps;
extern struct T t; extern const struct T ct; extern struct T *pt; extern const struct T *pct; extern union U u; extern const union U cu; extern CI ci; extern CI *pci;
struct S fs(void); const int *fpc(void); const struct S *fpcs(void); struct T ft(void); const int fci(void); const struct S fcs(void); const struct T *fpt(void);
extern const char *str; extern const _Bool kb; extern const double kd; extern const struct S *apcs[2]; extern int *const acp[2]; extern int *const (*pacp)[2];
'''
S=["s","cs","(*ps)","(*pcs)","as[0]","cas[1]","(*pcs2)","fs()","(*fpcs())","(*cps)","(*apcs[1])","fcs()","(1 ? cs : cs)","(1 ? s : cs)","(s = cs)"]
T=["t","ct","(*pt)","(*pct)","ft()","(*fpt())"]
lv=["n","k","*gp","cp","*cp","ccp","*ccp","ka[0]","*ka","ka","ta","ta[1]","*pta","(*pta)[1]","*pa","(*pa)[0]","kk[0]","kk[0][1]","**kk","*kk","*pka","(*pka)[2]","pka[0][1]","ppc[0]","**ppc","*ppc","*pcp","**pcp","vi","*pvi","cvi","*fpc()","fpc()[2]","fci()","ci","*pci","pci[3]","*str","str[1]","\"abc\"[0]","*\"abc\"","\"abc\"","kb","kd","apcs[0]","acp[0]","*acp[0]","acp","*pacp","(*pacp)[0]","u.um","u.ucm","cu.um","cu","u","&k","&ka","&cs","&s.cm","&cs.m","gp","fpc()","(const int)5","(CI)n","(const int){5}","(struct S const){1}","(const int[]){1,2}","(const int[]){1,2}[1]","((const int *)cp)[0]","*(const int *)&n","(int *const)cp","*&*&k","0[ka]","1[gp]","*(ka+1)","*(gp+1)","*(1 ? gp : gp)","*(1 ? cp : gp)","*(1 ? 0 : gp)","k ?: k","1 ? k : k","1 ? ka : ka","1 ? cp : cp","1 ? ccp : ccp","n = k","+k","-k","k + 0","!k","*(gp = ka)","*(gp += 1)","*gp++","*++gp","fpcs()->pm","*fpcs()->pm","(*&cs).m","(&cs)->m","(&s)->cm","(*(1 ? pcs : pcs)).m","(1 ? pcs : ps)->m","(*(const struct S *)ps).m","((const struct S *)ps)->a","((struct S *)pcs)->m"]
for x in S:
    lv+=[x]+[x+"."+f for f in ("m","cm","a","ca","a[1]","ca[0]","in","cin","in.q","in.cq","cin.q","cin.cq","pm","*pm" ,"cpm","vm","ia","ia[0]","ia[1].q","cia","cia[0]","cia[1].q") if not f.startswith("*")]+["*"+x+".pm","*"+x+".pcm","*"+x+".a","*"+x+".ca","*"+x+".cpm"]
for x in T:
    lv+=[x]+[x+"."+f for f in ("t0","an","acn","can","caa","caa[1]","deep")]+["*"+x+".caa"]
E=[]
for e in lv:
    E+=[e,f"({e})"]
    if not re.match(r"^[+\-!]|.*(^1 \?|= k|\?:)",e): E+=[f"*&({e})",f"(&({e}))[0]"]
    E+=[f"1 ? {e} : {e}"]
E=list(dict.fromkeys(E))
def test(cmd,mk,ext="c"):
    src=decl;base=decl.count("\n")
    for i,e in enumerate(E): src+=mk(i,e)+"\n"
    p=f"{A}/ql/{mk.__name__}.c";open(p,"w").write(src)
    r=subprocess.run(cmd+[p],capture_output=True,text=True)
    txt=r.stderr+r.stdout
    bad={}
    for m in re.finditer(r"(?:\.c:(\d+):\d+: error: (.*)|\.c\", line (\d+): (?:error|catastrophic error)[^:]*: (.*))",txt):
        l=int(m.group(1) or m.group(3))-base-1
        if 0<=l<len(E): bad.setdefault(l,(m.group(2) or m.group(4)))
    return bad
def valid(i,e): return f"void f{i}(void) {{ extern __typeof__({e}) x{i}; }}"
# const test: storing through the address of the object: memcpy-free: an object is const iff &x is not convertible to a pointer to non-const without -Werror=discarded-qualifiers; use generic type match instead
def konst(i,e): return f"void f{i}(void) {{ extern __typeof__({e}) x{i}; extern void *vp; static_assert(_Generic(1 ? &x{i} : vp, void *: 1, default: 0)); }}"
g=["gcc-16","-std=c23","-fsyntax-only","-fmax-errors=0","-Wno-all","-Werror=discarded-qualifiers"]
c=["clang-21","-std=c23","-fsyntax-only","-ferror-limit=0","-w","-Werror=incompatible-pointer-types-discards-qualifiers"]
c=["clang-21","-std=c23","-fsyntax-only","-ferror-limit=0","-Werror=incompatible-pointer-types-discards-qualifiers"]
f=[f"{A}/fe.sh"]
vg=test(g,valid);vc=test(c,valid)
E=[e for i,e in enumerate(E) if i not in vg and i not in vc]
print(len(E),"operands valid in both")
kg=test(g,konst);kc=test(c,konst)
# front end: error limit
def fetest(mk):
    global E
    allE=E;out={}
    for o in range(0,len(allE),60):
        E=allE[o:o+60]
        for l,m in test(["bash",f"{A}/fe.sh.nw"],mk).items(): out[o+l]=m
    E=allE
    return out
kf=fetest(konst)
import collections
print("gcc!=clang:",[(E[i],i in kg,i in kc) for i in range(len(E)) if (i in kg)!=(i in kc)][:40])
fv=fetest(valid)
print("fe invalid:",[(E[i],fv[i][:60]) for i in fv][:10])
print("fe messages:",collections.Counter(m[:80] for m in kf.values()).most_common(6))
lost=[i for i in range(len(E)) if (i in kg or i in kc) and i not in kf]
extra=[i for i in range(len(E)) if not(i in kg or i in kc) and i in kf]
print(len(kg),len(kc),len(kf),"lost by the front end:",len(lost),"extra:",len(extra),[E[i] for i in extra][:20])
open(f"{A}/ql/lost.txt","w").write("\n".join(E[i] for i in lost))
open(f"{A}/ql/kept.txt","w").write("\n".join(E[i] for i in range(len(E)) if i not in lost))
open(f"{A}/ql/decl.txt","w").write(decl)
