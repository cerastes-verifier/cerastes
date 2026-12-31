#!/usr/bin/env bash
D=$1; . "$D/build/env.sh"; export CERASTES_JOBS=${CERASTES_JOBS:-10}
env -C "$D" python3 scripts/shim_fingerprint.py --all > "$D/build/static-fp.log" 2>&1; echo "fingerprint rc=$? $(tail -1 "$D/build/static-fp.log" | cut -c1-200)"
env -C "$D" python3 scripts/stdlib_macros.py > "$D/build/static-macros.log" 2>&1; echo "macros rc=$? $(tail -1 "$D/build/static-macros.log" | cut -c1-200)"
