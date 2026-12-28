import sys,re
A=sys.argv[1]
I="struct I { int q; const int cq; };\n"
Sd=I+"struct S { int m; const int cm; int a[2]; const int ca[2]; struct I in; const struct I cin; int *pm; const int *pcm; int *const cpm; struct I ia[2]; const struct I cia[2]; };\n"
Td="struct T { int t0; struct { int an; const int acn; }; const struct { int can; int caa[2]; }; struct { const struct { int deep; }; }; };\n"
Ud="union U { int um; const int ucm; };\n"
D={"n":"int n;","k":"const int k = 5;","gp":"const int *gp;","cp":"int *const cp = 0;","ccp":"const int *const ccp = 0;","ka":"const int ka[3] = {1, 2, 3};","ta":"typedef int A3[3]; const A3 ta = {1, 2, 3};","pta":"typedef int A4[3]; const A4 *pta;","pa":"int (*pa)[3];",
"kk":"const int kk[2][2] = {{1, 2}, {3, 4}};","pka":"const int (*pka)[3];","ppc":"const int **ppc;","pcp":"int *const *pcp;","vi":"volatile int vi;","pvi":"volatile int *pvi;","cvi":"const volatile int cvi = 1;",
"s":Sd+"struct S s;","cs":Sd+"const struct S cs = {1};","ps":Sd+"struct S *ps;","pcs":Sd+"const struct S *pcs;","as":Sd+"struct S as[2];","cas":Sd+"const struct S cas[2] = {{1}, {2}};","pcs2":Sd+"typedef struct S const CS; CS *pcs2;","cps":Sd+"struct S *const cps = 0;",
"t":Td+"struct T t;","ct":Td+"const struct T ct = {1};","pt":Td+"struct T *pt;","pct":Td+"const struct T *pct;","u":Ud+"union U u;","cu":Ud+"const union U cu = {1};","ci":"typedef const int CI; CI ci = 5;","pci":"typedef const int CI2; CI2 *pci;","CI":"typedef const int CI;",
"fs":Sd+"struct S fs(void);","fpc":"const int *fpc(void);","fpcs":Sd+"const struct S *fpcs(void);","ft":Td+"struct T ft(void);","fci":"const int fci(void);","fcs":Sd+"const struct S fcs(void);","fpt":Td+"const struct T *fpt(void);",
"str":"const char *str;","kb":"const _Bool kb = 1;","kd":"const double kd = 1.0;","apcs":Sd+"const struct S *apcs[2];","acp":"int *const acp[2] = {0, 0};","pacp":"int *const (*pacp)[2];","S":Sd}
rows=open(f"{A}/ql/lost.txt").read().split("\n")
n=0
for i,e in enumerate(rows):
    ids=[x for x in dict.fromkeys(re.findall(r"(?<![\w.>])[A-Za-z_]\w*",re.sub(r"->\w+","",e))) if x in D]
    pre="";seen=set()
    for x in ids:
        for l in D[x].split("\n"):
            if l not in seen: seen.add(l);pre+=l+"\n"
    open(f"{A}/ql/r/q{i:04d}.c","w").write(f"#include <cerastes.h>\n{pre}typedef __typeof__({e}) Q;\nint f(void) {{ return (int)sizeof(Q); }}\n// {e}\n")
    n+=1
print(n)
