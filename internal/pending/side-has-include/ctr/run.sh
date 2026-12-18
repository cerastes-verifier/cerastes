#!/usr/bin/env bash
# Runs inside the container (ctr.sh): installs the probe headers into the container's own /usr/include, then verifies each probe in
# c23 and c++20 through the regeneration hook (no Silicon: a positive ends at "Silicon did not finish", exit 3; a refusal exits 2 first).
set -u
W=$1; E=$2; B=$3
cp "$E/sys/"cerastes_probe_*.h /usr/include/
cd "$E/ctr"
for f in p_a.c p_b.c p_c.c p_d.c p_e.c p_f.c p_g.c p_h.c; do
  for std in c23 c++20; do
    echo "=== $f --std=$std"
    "$B" verify "$f" --std=$std --cerastes_verify_selftest=silicon_timeout 2>&1 | grep -v '^ *$'
    echo "exit ${PIPESTATUS[0]}"
  done
done
