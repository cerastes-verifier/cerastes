#!/bin/bash
# usage (in the lane, cwd /work/cerastes): lintcmp.sh <tag>   : lints regen, vir and the six audit corpora with the lane's scripts/lint_viper.py,
# writes build/e1e2e-lint0/<tag>.* and prints the set-differences against the *.base.lint files
tag=$1
cd /work/cerastes
d=build/e1e2e-lint0
bash $d/shardlint.sh scripts/lint_viper.py $d/regen.$tag.lint $d/regen > /dev/null
bash $d/shardlint.sh scripts/lint_viper.py $d/vir.$tag.lint $d/vir > /dev/null
for L in E1 E2a E3a E3b S4 S5; do bash $d/shardlint.sh scripts/lint_viper.py $d/corp-$L.$tag.lint build/e1e2e-lintcorpus/$L > /dev/null; done
echo "regen: $(wc -l < $d/regen.$tag.lint) problem lines (base $(wc -l < $d/regen.base.lint)); vir: $(wc -l < $d/vir.$tag.lint) (base $(wc -l < $d/vir.base.lint))"
for L in E1 E2a E3a E3b S4 S5; do
  b=$d/corp-$L.base.lint; n=$d/corp-$L.$tag.lint
  echo "corpus $L: base $(wc -l < $b) now $(wc -l < $n); new-not-in-base $(comm -13 $b $n | wc -l); gone $(comm -23 $b $n | wc -l)"
  comm -13 $b $n > $d/corp-$L.$tag.NEW
  comm -23 $b $n > $d/corp-$L.$tag.GONE
done
