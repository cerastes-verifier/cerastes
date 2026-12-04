#!/bin/bash
# usage: marker_run.sh <worktree> ; copies <worktree>/src/{vir,viper} to <worktree>/build/m4.5e2/il/m/src, applies marker_apply.py, builds its own selftest, runs it, writes marker-raw.txt/marker-silent.txt
set -e
W=$1; M=$W/build/m4.5e2/il/m
rm -rf $M; mkdir -p $M/src $M/obj $M/out
cp -r $W/src/vir $W/src/viper $M/src/
cp -r $M/src $M/src.orig
python3 $W/build/m4.5e2/il/marker_apply.py $M/src
diff -ru $M/src.orig $M/src > $W/build/m4.5e2/il/marker.patch || true
cd $M
for f in vir/vir vir/check vir/lowered vir/lower viper/emit viper/prelude viper/posmap viper/selftest; do echo "clang++-21 -I$M/src/vir -I$M/src/viper -g -std=c++20 -Wall -Wextra -o obj/$(echo $f | tr / _).o -c $M/src/$f.cpp"; done > build.cmds
cat build.cmds | xargs -P 8 -I{} sh -c '{}'
clang++-21 -o selftest obj/*.o
./selftest out > marker-raw.txt 2> marker-stderr.txt || true
grep '^MARK' marker-raw.txt | awk '{split($3,a,"="); split($5,e,"="); if (a[2]>0 && e[2]+0==0) print}' > marker-silent.txt
