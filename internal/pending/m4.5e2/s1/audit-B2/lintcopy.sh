#!/bin/sh
# audit B2 item 2: lint every kept .vpr of the copy probes
cd /work/cerastes || exit 2
for v in build/audit-B2/out/copy/*.vpr; do
  r=$(python3 scripts/lint_viper.py "$v" 2>&1 | tail -3 | tr '\n' ' ')
  echo "$(basename $v): $r"
done
