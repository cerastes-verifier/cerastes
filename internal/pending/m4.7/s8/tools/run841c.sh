#!/usr/bin/env bash
# run841c.sh [frozen name, default q841d]: repoint tmc-841 at that build, run every draft of Q841, lint the kept Viper, probe every positive, time every file
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s8
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7
C=$S/tmc-841; F=$S/frozen/${1:-q841d}; T=$S/test-mutator-c; D=$S/test-mutator/Q841/tests/memory
[ -f $F/README ] || { echo "$F is not ready"; exit 2; }
(cd $F && sha256sum -c SHA256SUMS) || exit 1
for b in cerastes cerastes-fe cerastes-vir-selftest; do ln -sfn $F/$b $C/build/$b; done
sed -i -e "s#^export CERASTES_FE=.*#export CERASTES_FE=\"$F/cerastes-fe\"#" -e "s#^export CERASTES_VERIFY=.*#export CERASTES_VERIFY=\"$F/cerastes\"#" $C/build/env.sh
rm -f $C/tests/memory/static_header_* $C/tests/memory/negative/static_header_* $C/tests/memory/headers/static_header_* $C/tests/memory/probe_*
cp $D/headers/static_header_*.h $C/tests/memory/headers/; cp $D/static_header_*.c* $C/tests/memory/; cp $D/negative/static_header_* $C/tests/memory/negative/
(cd $C && ls tests/memory/static_header_* tests/memory/negative/static_header_*) > $T/q841.lst
echo "drafts: $(wc -l < $T/q841.lst)"; echo "java: $(pgrep -c java)"; free -g | sed -n 2p; date -u
nice -n 10 timeout 900 $S/tools/runtests.sh $C $T/q841.lst 4 $T/q841c.log; echo "runner rc=$?"; date -u
grep -v "^PASS" $T/q841c.log | cut -c1-300 | head -60
echo "--- lint"; CERASTES_JOBS=1 nice -n 10 python3 $W/scripts/lint_viper.py --jobs 1 $C/build/vpr 2>&1 | tail -5
python3 $T/probes841.py || exit 1
rm -rf $T/q841-out; mkdir -p $T/q841-out
{ for p in $(cat $T/q841.lst) $(cd $C && ls tests/memory/probe_*.c*); do
    modes="c23 c++20"; case $p in *.cpp) modes=c++20;; esac; grep -q '^// mode: c23$' $C/$p && modes=c23
    for m in $modes; do echo "$p $m"; done; done; } | nice -n 10 xargs -n 2 -P 4 bash $T/one841.sh | sort > $T/q841-times.txt
echo "--- probes"
for f in $C/tests/memory/probe_*.c*; do b=$(basename $f); n=${b%.*}; n=${n#probe_}
  modes="c23 c++20"; case $b in *.cpp) modes=c++20;; esac
  for m in $modes; do
    want=$(grep -n "// probe" $f | cut -d: -f1 | sed "s/^/$b:/" | tr '\n' ' ')
    [ $n = inline ] && want="headers/static_header_inline_probe.h:$(grep -n '// probe' $C/tests/memory/headers/static_header_inline_probe.h | cut -d: -f1) $want"
    got=$(grep -E ': error: ' $T/q841-out/$b.$m.out | sed -E 's#^tests/memory/##; s#: error: check:.*##; s#: error: (.*)#:OTHER:\1#' | tr '\n' ' ')
    v=FAIL-AS-EXPECTED; [ "$(echo $want | tr ' ' '\n' | sort)" = "$(echo $got | tr ' ' '\n' | sort)" ] || v="MISMATCH want=[$want] got=[$got]"
    echo "$n $m $v"
  done; done
python3 $T/probes841.py --clean
echo "--- refusals (mode count, message)"
for f in $(grep negative $T/q841.lst | grep -v _wrong); do n=$(basename $f); echo "== $n"; grep -h "error #" $T/q841-out/$n.*.out | sed -E 's/^"tests\/memory\/negative\/(\.\.\/headers\/)?static_header_//; s/ is not supported by "cerastes verify".*//; s/\(a `static`.*//; s/\(declare it in.*//; s/\(define it in.*//' | sort | uniq -c | cut -c1-230; done
ps -eo pid,args | grep -E "tmc-841/build|frozen/q841c" | grep -v -e grep -e run841c | head
