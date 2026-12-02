#!/usr/bin/env bash
# LW: the advisor's follow-ups 1, 2, 4 (single-file probes; read-only on the repository)
export PYTHONDONTWRITEBYTECODE=1
cd /work/cerastes
L=build/audit-LW
echo "== 2: y2 control (no alloc_arr_struct_*): emit both modes, then the two-edit battery"
mkdir -p $L/y2/out
for m in c23 c++20; do build/cerastes verify $L/y2/y2_control_no_arrays.c --std=$m --keep-vpr=$L/y2/out/y2.$m.vpr --cerastes_verify_selftest=silicon_timeout > $L/y2/out/y2.$m.log 2>&1; echo "$m rc=$? (3 = the silicon_timeout hook)"; done
grep -c "^method alloc_arr_struct" $L/y2/out/y2.c23.vpr
python3 -B scripts/lint_viper.py $L/y2/out/y2.c23.vpr | tail -1
python3 -B $L/twoedit.py $L/te_y2.tsv 4 $L/y2/out/y2.c23.vpr >/dev/null 2>&1; cut -f3,5-8 $L/te_y2.tsv | sort | uniq -c
echo "== 1: two-edit on the extra-class outputs that lint clean (x1, x2)"
python3 -B $L/twoedit.py $L/te_x.tsv 8 $L/x/out/x1_contract_body.c23.vpr $L/x/out/x2_body_load.c23.vpr $L/x/out/x5_wrong.c23.vpr >/dev/null 2>&1; cut -f3,5-8 $L/te_x.tsv | sort | uniq -c
echo "== 1: witnessed-method lines that state len(member(<formal>, k)) == N (N>1) AND load a pointer outside acc(...)"
python3 -B - <<'PY'
import os, re, sys, collections
sys.path.insert(0, "scripts")
import lint_viper as lv
c = collections.Counter(); ex = []
for root in ("build/audit-LW/regen", "build/audit-LW/vir"):
    for d, _ds, fs in os.walk(root):
        for f in fs:
            if not f.endswith(".vpr"): continue
            lines = open(os.path.join(d, f)).read().split("\n"); w = False
            for i, l in enumerate(lines):
                if l.startswith("method "): w = "cerastes:struct-types" in l; continue
                if not w: continue
                if not re.search(r"len\(member\(p_[\w$']+, \d+\)\) == ([2-9]|\d\d)", l): continue
                if lv.loaded_types(l) or re.search(r"(?<![\w$'.])hv_", l):
                    c["both"] += 1
                    if len(ex) < 6: ex.append((os.path.join(d, f), i + 1, l.strip()[:200]))
print(dict(c)); [print(e) for e in ex]
PY
echo "== 4: a witness entry on a pf_..__wf head"
f=$L/regen/tests/memory/range_struct_pure_beside.c.c++20.vpr
mkdir -p $L/pf; sed -E 's/^(method pf_first__0__wf\(p_a__0: Ref, p_m__1: Int, res: Int, hv_e0_pre: Int\))$/\1 \/\/ cerastes:struct-types p_a__0=struct_1_B/' $f > $L/pf/pf_entry.vpr; cp $f.map $L/pf/pf_entry.vpr.map
diff $f $L/pf/pf_entry.vpr
echo "j2a: $(python3 -B scripts/lint_viper.py $L/pf/pf_entry.vpr | head -1 | cut -c1-260)"
echo "j2:  $(python3 -B $L/j2/scripts/lint_viper.py $L/pf/pf_entry.vpr | head -1 | cut -c1-260)"
