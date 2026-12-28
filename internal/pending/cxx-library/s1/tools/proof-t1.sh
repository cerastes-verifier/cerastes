#!/usr/bin/env bash
# proof-t1.sh: the regeneration, the VIR self-test files and the raw refusal texts of the base driver (S/bin/cerastes-base-v1) and of a frozen driver over the SAME tests (S/base-tree). No Silicon.
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s1; F=${1:-t1}; O=$S/proof-$F
for p in base $F; do
  if [ $p = base ]; then [ -e $S/proof-base/DONE ] && continue; C=$S/bin/cerastes-base-v1; D=$S/proof-base; else C=$S/frozen/$F/cerastes; D=$O; fi
  mkdir -p $D/bin; ln -sf $C $D/bin/cerastes
  env -C $S/base-tree CERASTES_JOBS=1 nice -n 5 python3 scripts/regen_vpr.py --out $D/vpr --cerastes $C -j 8 > $D/regen.log 2>&1; echo "$p regen rc=$? $(date -u +%H:%M:%SZ) $(tail -1 $D/regen.log)"
  env -C $S/base-tree CERASTES_JOBS=1 MEM_ONE=16G $S/tools/memrun nice -n 5 python3 $S/tools/rejtexts.py $D/rej-out $D/bin -j 4 > $D/rejtexts.log 2>&1; echo "$p rejtexts rc=$? $(date -u +%H:%M:%SZ) $(tail -1 $D/rejtexts.log)"
  touch $D/DONE
done
python3 $S/tools/cmpvpr.py $S/proof-base/vpr $O/vpr; python3 $S/tools/cmptexts.py $S/proof-base/rej-out $O/rej-out
