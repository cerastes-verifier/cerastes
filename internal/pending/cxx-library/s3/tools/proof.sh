#!/usr/bin/env bash
# proof.sh <frozen> [jobs]: the regeneration of all Viper and the raw refusal texts of a frozen driver over the tests of S/cn-wt (72c47ad6dc's tests) into S/proof-<frozen>. No prover.
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s3; F=$1; J=${2:-6}; D=$S/proof-$F
. $S/cn-wt/build/env.sh
mkdir -p $D/bin; ln -sf $S/frozen/$F/cerastes $D/bin/cerastes
env -C $S/cn-wt CERASTES_JOBS=1 nice -n 10 python3 scripts/regen_vpr.py --out $D/vpr --cerastes $S/frozen/$F/cerastes -j $J > $D/regen.log 2>&1; echo "$F regen rc=$? $(date -u +%H:%M:%SZ) $(tail -n 1 $D/regen.log | cut -c1-200)"
env -C $S/cn-wt CERASTES_JOBS=1 nice -n 10 python3 $S/tools/rejtexts.py $D/rej-out $D/bin -j $J > $D/rejtexts.log 2>&1; echo "$F rejtexts rc=$? $(date -u +%H:%M:%SZ) $(tail -n 1 $D/rejtexts.log | cut -c1-200)"
# vlibc's own sources are found only from the tree that a driver was built in: proof.sh <frozen> <jobs> <that tree>
if [ -n "${3:-}" ]; then env -C $3 CERASTES_JOBS=1 nice -n 10 python3 $3/scripts/regen_vpr.py --out $D/vpr-own --cerastes $S/frozen/$F/cerastes --only tests/vlibc -j $J > $D/regen-own.log 2>&1; echo "$F own-tree regen rc=$? $(tail -n 1 $D/regen-own.log | cut -c1-200)"; fi
touch $D/DONE
