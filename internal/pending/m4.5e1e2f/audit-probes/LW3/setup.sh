#!/usr/bin/env bash
# LW3 audit: the weakened lint (weak1: the combine's pinning to the entry's type removed, `authoritative` returns every run), from the lane's HEAD (j4 = lint47).
set -e
cd /work/cerastes
D=build/audit-LW3
mkdir -p $D/weak1
git archive HEAD scripts internal/decisions | tar -x -C $D/weak1
python3 - <<'PY'
p = 'build/audit-LW3/weak1/scripts/lint_viper.py'
s = open(p).read()
old = '        return own or list(range(len(runs)))\n'
assert s.count(old) == 1
s = s.replace(old, '        return list(range(len(runs)))  # LW3 weak1: the pinning to the entry type removed\n')
open(p, 'w').write(s)
PY
md5sum scripts/lint_viper.py $D/weak1/scripts/lint_viper.py build/audit-LW/base/scripts/lint_viper.py
diff scripts/lint_viper.py $D/weak1/scripts/lint_viper.py || true
