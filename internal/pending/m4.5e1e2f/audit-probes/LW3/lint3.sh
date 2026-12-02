#!/usr/bin/env bash
# LW3 audit: lint each .vpr with the base (8ae0d0f2), lint47 (scripts/) and weak1; SHOW=1 prints the problem lines
export PYTHONDONTWRITEBYTECODE=1
for f in "$@"; do
  b=$(python3 build/audit-LW/base/scripts/lint_viper.py $f 2>&1); n=$(python3 scripts/lint_viper.py $f 2>&1); w=$(python3 build/audit-LW3/weak1/scripts/lint_viper.py $f 2>&1)
  echo "$f | base: $(echo "$b" | tail -1) | lint47: $(echo "$n" | tail -1) | weak1: $(echo "$w" | tail -1)"
  [ "${SHOW:-0}" = 1 ] && { echo "$b" | sed 's/^/  B /' | cut -c1-330; echo "$n" | sed 's/^/  N /' | cut -c1-330; echo "$w" | sed 's/^/  W /' | cut -c1-330; }
done
