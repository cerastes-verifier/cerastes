# the lint class over real files of the new lowering: a sample of its mutants under the new lint
import random, sys, time
from pathlib import Path
S=Path(sys.argv[1]); sys.path.insert(0,str(S/"audit-u-wt/scripts"))
import lint_mutate as lm, lint_viper as lv
rnd=random.Random(3); t0=time.time(); allm=[]
for f in sys.argv[3:]:
    ls=Path(f).read_text().split("\n"); mp=Path(f+".map").read_text()
    allm+=[(f,ls,mp,m) for m in lm.generate(ls,frozenset({"chain-condition"}),"contracts",mp)]
rnd.shuffle(allm); n=0; alive=[]
for f,ls,mp,m in allm:
    if time.time()-t0>float(sys.argv[2]): break
    a,b=lm.apply(ls,mp,m); n+=1
    if not lv.lint_vpr(a,b,"t.vpr","t.vpr.map"): alive.append((f.split("/")[-1],m.line,m.desc))
print("mutants",len(allm),"run",n,"clean",len(alive)); [print("  CLEAN",x) for x in alive[:20]]
