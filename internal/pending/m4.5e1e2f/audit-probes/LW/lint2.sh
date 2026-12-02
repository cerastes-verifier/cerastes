#!/usr/bin/env bash
# LW audit: lint each .vpr with the base (8ae0d0f2) lint and this snapshot's; print both verdicts and the j2a problem lines
export PYTHONDONTWRITEBYTECODE=1
for f in "$@"; do
  b=$(python3 build/audit-LW/base/scripts/lint_viper.py $f 2>&1); n=$(python3 scripts/lint_viper.py $f 2>&1)
  echo "$(basename $f) | base: $(echo "$b" | tail -1) | j2a: $(echo "$n" | tail -1)"
  [ "${SHOW:-0}" = 1 ] && { echo "$b" | sed 's/^/  B /' | cut -c1-330; echo "$n" | sed 's/^/  N /' | cut -c1-330; }
done
