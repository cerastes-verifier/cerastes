import random, sys
# gen.py <seed> <out.c>: a random loop over an owning member; NATIVE adds a failing allocator and a pass counter
seed=int(sys.argv[1]); R=random.Random(seed); c=R.choice
def cond(): return c(["i == 0","i == 1","i == k","i < k","i > 0","first","i < 2","s.data == NULL","s.data != NULL","i < 9","k == 9"])
FILL="if (s.data == NULL) {\n s.data = (int *)malloc(sizeof(int));\n if (s.data != NULL) {\n *s.data = i;\n }\n }"
READ="if (s.data != NULL) {\n s.n = *s.data;\n }"
WRITE="if (s.data != NULL) {\n *s.data = i;\n }"
DROP="free(s.data);\n s.data = NULL;"
RENEW="free(s.data);\n s.data = (int *)malloc(sizeof(int));"
kind=c(["while","while","while","for","for","do"])
def pre(d=0):
    x=R.random()
    if x<.25: return READ
    if x<.42: return FILL
    if x<.5: return WRITE
    if x<.58: return DROP
    if x<.64: return RENEW
    if x<.70: return "n = n + 0;"
    if x<.74 : return "if (%s) {\n break;\n }"%cond()
    if d>1: return READ
    if x<.92:
        b="\n ".join(pre(d+1) for _ in range(R.randint(0,2)))
        inc="" if kind=="for" else "i = i + 1;\n first = false;\n"
        return "if (%s) {\n %s\n %s continue;\n }"%(cond(),b,inc)
    return "if (%s) {\n %s\n }"%(cond(),"\n ".join(pre(d+1) for _ in range(R.randint(1,2))))
def store():
    x=R.random()
    if x<.45: return RENEW
    if x<.65: return DROP+"\n s.data = (int *)malloc(sizeof(int));"
    if x<.95: return "struct buf t = { NULL, 0 };\n t.data = (int *)malloc(sizeof(int));\n free(s.data);\n s = t;\n t.data = NULL;"
    return "if (%s) {\n %s\n }"%(cond(),RENEW)
def post(): return c(["s.n = i;","n = tick(i);","CERASTES_CHECK(i < 3);","int q = i;\n n = q;","n = s.n;","s.n = s.data == NULL ? 1 : 2;"])
init=c(["","","s.data = (int *)malloc(sizeof(int));\n if (s.data != NULL) {\n *s.data = 7;\n }","s.data = (int *)malloc(sizeof(int));"])
body=[pre() for _ in range(R.randint(1,3))]+[store(),"PASS;"]+[post() for _ in range(R.randint(0,2))]
if R.random()<.12: body.append(c([WRITE,READ]))
if kind!="for": body.append("first = false;\n i = i + 1;")
else: body.append("first = false;")
B="\n ".join(body)
after=c([READ,WRITE,"",""])
hi="2" if kind=="do" else "3"
inv="CERASTES_INVARIANT(0 <= i && i <= %s)\n CERASTES_DECREASES(3 - i)\n"%hi
loop={"while":inv+"while (i < 3) {\n %s\n }"%B,"for":inv+"for (; i < 3; i = tick(i)) {\n %s\n }"%B,"do":inv+"do {\n %s\n } while (i < 3);"%B}[kind]
src="""#include <cerastes.h>
#include <stdlib.h>
#ifdef NATIVE
#include "shim.h"
#define PASS passes++
#else
#define PASS
#endif

struct buf {
  int *data CERASTES_OWNING;
  int n;
};

int tick(int i)
    CERASTES_REQUIRES(0 <= i && i < 10)
    CERASTES_ENSURES(r, r == i + 1)
{
  return i + 1;
}

int f(int k)
    CERASTES_REQUIRES(0 <= k && k <= 3)
{
  struct buf s = { NULL, 0 };
  int n = 0;
  int i = 0;
  bool first = true;
  %s
  %s
  %s
  if (s.n == 12345) {
    n = 1;
  }
  free(s.data);
  s.data = NULL;
  return n;
}

#ifdef NATIVE
#include "shim_main.h"
#endif
"""%(init,loop,after)
d=0; out=[]
for l in src.split("\n"):
    l=l.strip()
    if not l: continue
    if l.startswith("}"): d-=1
    out.append("  "*max(d,0)+l)
    if l.endswith("{"): d+=1
open(sys.argv[2],"w").write("// %s\n"%kind+"\n".join(out)+"\n")
