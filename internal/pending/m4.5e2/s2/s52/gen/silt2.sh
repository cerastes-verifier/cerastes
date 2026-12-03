#!/usr/bin/env bash
# Silicon's own time for files already in lane il build/s52/...; usage: silt2.sh <rounds> <lane-relative files...>; output build/m4.5e2/s52/time-cd.txt
cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s2
. build/m4.5e2/box.env
export TMPDIR=$PWD/build/m4.5e2/tmp
rounds=$1; shift
cat > build/m4.5e2/tmp/silt_remote.sh <<EOS
. build/env.sh
for r in \$(seq 1 $rounds); do
  for f in $*; do
    out=\$("\$CERASTES_JAVA" -Xss128m -jar "\$SILICON_JAR" --z3Exe "\$Z3_EXE" --numberOfErrorsToReport 0 --numberOfParallelVerifiers 1 "\$f" 2>&1)
    t=\$(echo "\$out" | grep -o 'in [0-9.]*s' | head -1)
    echo "\$(basename \$f) \$t load=\$(cut -d' ' -f1-3 /proc/loadavg)"
  done
done
EOS
scp -q -i ~/.ssh/id_rsa build/m4.5e2/tmp/silt_remote.sh matt@clang4.cpp.al:cerastes-e1e2/il/build/s52/silt_remote.sh
scripts/box_lane.sh run il bash build/s52/silt_remote.sh > build/m4.5e2/s52/time-cd.txt 2>&1
cat build/m4.5e2/s52/time-cd.txt; ssh -i ~/.ssh/id_rsa matt@clang4.cpp.al uptime
