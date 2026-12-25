"""survey.py: tests and examples in which a function without a body (or a typedef'd function type) has a contract that names a file-scope `static` variable or a static function. Text scan: candidates only."""
import re, sys
from pathlib import Path
R=Path('.')
fs=[p for d in ('tests','doc/modules/ROOT/examples') for p in (R/d).rglob('*') if p.suffix in('.c','.cpp','.h','.hpp') and p.is_file()]
n=0
for p in fs:
    t=p.read_text(errors='replace'); t2=re.sub(r'//[^\n]*|/\*.*?\*/',lambda m:' '*0+'\n'*m.group(0).count('\n'),t,flags=re.S)
    names=set(re.findall(r'^\s*static\s+(?!assert)(?:inline\s+)?(?:const\s+)?(?:struct\s+|unsigned\s+|enum\s+)?\w+[\s*]+(\w+)\s*(?:=|;|\[|\()',t2,flags=re.M))
    names|=set(re.findall(r'^\s*(?:namespace\s*\{)[^}]*?\b(\w+)\s*(?:=|;)',t2,flags=re.M|re.S)) if 'namespace {' in t2 else set()
    if not names: continue
    # declarations: text ending in `)` `;` with a CERASTES_ contract before it and no `{`
    for m in re.finditer(r'(?:^|[;}])([^;{}]*?\bCERASTES_(?:REQUIRES|ENSURES|PRE|POST)\s*\([^;{}]*\))\s*;',t2,flags=re.S):
        d=m.group(1); c=d[d.index('CERASTES_'):]
        hit=sorted(x for x in names if re.search(r'(?<![\w>.])'+x+r'\b',c))
        if hit:
            n+=1; print(p, hit, '|', re.sub(r'\s+',' ',d)[:110])
print(n,'candidates of',len(fs),'files')
