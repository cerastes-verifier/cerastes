#!/usr/bin/env bash
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14; S=$W/build/s14/s1; cd "$W" || exit 1
. build/env.sh
rm -rf "$S/newk3"; mkdir -p "$S/newk3"
python3 - "$S/k2/vpr" "$S/c2/vpr" "$S/newk3" <<'PY'
import os,sys,shutil
a,b,o=sys.argv[1:]
n=0
for d,_,fs in os.walk(b):
    for f in fs:
        p=os.path.join(d,f); r=os.path.relpath(p,b)
        if (f.endswith(".vpr") or f.endswith(".vpr.map")) and not os.path.exists(os.path.join(a,r)):
            shutil.copy(p,os.path.join(o,r.replace("/","__"))); n+=f.endswith(".vpr")
print(n,"new .vpr files")
PY
CERASTES_JOBS=5 python3 scripts/lint_viper.py "$S"/newk3/*.vpr 2>&1 | tail -4 | cut -c1-300
