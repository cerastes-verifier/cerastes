import re,collections
from pathlib import Path
new=Path("build/e1e2f-lint-ref/texts.0.NEW").read_text().splitlines()
td=Path("build/e1e2f-lint-ref/td.0.NEW").read_text().splitlines()
need=sorted({l.split(":")[0] for l in new if "type witness" in l})
fix={}
for f in Path("scripts/testdata").rglob("*.vpr"):
    fix[f.read_text()]=str(f)
exact=[f for f in need if Path(f).read_text() in fix]
print("texts needing an entry:",len(need),"; byte-equal to a fixture:",len(exact),"; others (inline builders, mutants of fixtures or of builders):",len(need)-len(exact))
needfix=sorted({l.split(":")[0] for l in td if "type witness" in l})
print("fixture files with a witness-entry problem:",len(needfix))
def sig(t): return tuple(re.sub(r" //.*","",l) for l in t.split("\n") if l.startswith("method "))
others=[Path(f).read_text() for f in need if Path(f).read_text() not in fix]
fixsig={sig(t) for t in fix}
print("clusters among the others:",len({sig(t) for t in others}),"; with a fixture's head signature:",len({sig(t) for t in others if sig(t) in fixsig}))
d=collections.Counter(sig(t) for t in others if sig(t) not in fixsig)
print("clusters of inline-builder texts (no fixture with that signature):",len(d))
