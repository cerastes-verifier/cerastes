# root folds on demand with a payload and a block site of the clause list, by depth: where a hand-over has no nested block, the separation row of question 1208 would be new
import sys, re
sys.path.insert(0, '/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1/tools')
import unnest as U
from pathlib import Path
R = Path(sys.argv[1]); pat = sys.argv[2]
for p in sorted(R.rglob(pat)):
    t = p.read_text()
    if 'if (perm(PL_' not in t: continue
    L = t.split('\n'); f = U.File(L, U.read_map(Path(str(p) + '.map'))); fo = []; U.find_folds(U.parse(L), fo); one = many = 0
    for nd, sib, at in fo:
        m = U.ROOT_HEAD.match(nd.text); a = m.group(2); sites = [s for s, _ in U.root_sites(f, sib, at, a)]
        if not sites: continue
        texts = [k.text.strip() for k in nd.kids]
        links = {x.group(1) for k in texts for x in [re.match(r"assert \(" + re.escape(a) + r" != null\) ==> \(perm\(PL_\w+\((.+)\)\) >= write\)", k)] if x}
        leaf = re.compile(r"^assert \(" + re.escape(a) + r" != null\) ==> \(\((loc\(member\(" + re.escape(a) + r", \d+\), 0\)\.v_\w+) != null\) ==> ")
        pay = {k.group(1) for x in texts for k in [leaf.match(x)] if k and k.group(1) not in links}
        nested = any(re.match(r"if \(.*&& \(perm\(PL_\w+\(.*\)\) < write\)\) \{", k) for k in texts)
        if pay: many += nested; one += not nested
    if one or many: print(p.relative_to(R), '| depth one:', one, '| more:', many)
