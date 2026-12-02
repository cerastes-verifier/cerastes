#!/usr/bin/env bash
# LW audit, independent of lintcmp.py: both lints' CLIs over every .vpr under a corpus, in batches; then the set differences of problem lines and of refused files.
# usage (lane container): bash build/audit-LW/cmp2.sh <corpus dir> <out prefix> [jobs]
export PYTHONDONTWRITEBYTECODE=1
c=$1; o=$2; j=${3:-24}
find $c -name '*.vpr' | sort > $o.files
for L in base new; do
  if [ $L = base ]; then lint=build/audit-LW/base/scripts/lint_viper.py; else lint=scripts/lint_viper.py; fi
  xargs -a $o.files -n 40 -P $j python3 $lint 2>&1 | grep -v '^lint_viper: ' | sort -u > $o.$L
done
comm -13 $o.base $o.new > $o.NEW; comm -23 $o.base $o.new > $o.GONE
cut -d: -f1 $o.base | sort -u > $o.base.files; cut -d: -f1 $o.new | sort -u > $o.new.files
echo "files $(wc -l < $o.files); base lines $(wc -l < $o.base) files $(wc -l < $o.base.files); new lines $(wc -l < $o.new) files $(wc -l < $o.new.files)"
echo "lines newly refused $(wc -l < $o.NEW); lines gone $(wc -l < $o.GONE)"
echo "files newly refused: $(comm -13 $o.base.files $o.new.files | wc -l)"; comm -13 $o.base.files $o.new.files | head -20
echo "files newly clean: $(comm -23 $o.base.files $o.new.files | wc -l)"; comm -23 $o.base.files $o.new.files | head -40
