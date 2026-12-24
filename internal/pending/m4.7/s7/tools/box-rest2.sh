#!/usr/bin/env bash
# box-rest2.sh (runs on the box, detached): what follows when our full check stops.
# 1. It ended green: DONE. 2. It stopped in the harness self-test and EVERY failed unit is one of the classes that run_selftests.py runs alone because they measure time: each is run
# again alone, three times; if all pass, check.sh's stages from the tests on run (the self-tests' stage is not repeated and is named in the log). 3. It stopped at the tests stage and
# every failing result is a Silicon time limit: the later stages on the same output, then those tests alone. Anything else: nothing is started and it says so. One instance (flock).
set -uo pipefail
R="$HOME/cerastes-m4.7/base"; B="$R/build"; C=m4.7-s7-check
exec 9> "$B/m47s7-rest.lock"; flock -n 9 || { echo "another instance runs"; exit 2; }; echo $$ > "$B/m47s7-rest.pid"
until [ -s "$B/m47s7-check.exit" ]; do sleep 30; done
rc=$(head -1 "$B/m47s7-check.exit"); L="$B/m47s7-check.log"; echo "$(date -u +%FT%TZ) the check ended with exit $rc"
[ "$rc" = 0 ] && { echo "GREEN: nothing to do"; echo DONE; exit 0; }
patch() { # patch <out> <self-test off?> <tests off?>
python3 - "$R/scripts/check.sh" "$@" <<'PY'
import sys
t = open(sys.argv[1]).read(); out, st, te = sys.argv[2:5]
def once(old, new):
    global t
    assert t.count(old) == 1, old
    t = t.replace(old, new)
if st == '1': once('if runs "harness self-test"; then', 'if false; then')
if te == '1': once('  python3 scripts/run_tests.py --pr-base="$pr_base" ${long_flag:+"$long_flag"}\n', '  echo "not run here: see the first log"\n')
once("printf '\\ncheck.sh: all green\\n'", "printf '\\ncheck.sh, the stages of this part: all green\\n'")
open(out, 'w').write(t)
PY
chmod +x "$1"; }
part() { docker exec -e CERASTES_JOBS="${CERASTES_JOBS:-24}" $C bash -c "cd /work/cerastes && CERASTES_LONG=1 build/$1.sh 2>&1 | python3 -u build/m47s7-stamp.py > build/$1.log; echo \${PIPESTATUS[0]} > build/$1.exit"; echo "$(date -u +%FT%TZ) $1 ended with exit $(cat "$B/$1.exit")"; }
last=$(grep '^==== ' "$L" | tail -1); echo "stopped in: $last"
if grep -q '^==== harness self-test' <<<"$last"; then
  units=$(sed -n 's/^run_selftests: FAILED: .*(\(.*\))$/\1/p' "$L" | tr ',' '\n' | tr -d ' '); alone=$(sed -n 's/^FAIL  \([A-Za-z_.0-9]*\):.*(alone)$/\1/p' "$L" | sort -u)
  [ -n "$units" ] && [ "$(sort -u <<<"$units")" = "$alone" ] || { echo "OTHER FAILURES than the classes that run alone: $units: nothing started"; echo DONE; exit 1; }
  for u in $units; do for i in 1 2 3; do docker exec $C bash -c "cd /work/cerastes && python3 scripts/${u%%.*}.py ${u#*.} > build/m47s7-again.log 2>&1"; r=$?; echo "$(date -u +%FT%TZ) $u again ($i): exit $r"; [ $r = 0 ] || { echo "it fails again: nothing started"; echo DONE; exit 1; }; done; done
  patch "$B/m47s7-part2.sh" 1 0; part m47s7-part2; L="$B/m47s7-part2.log"; rc=$(cat "$B/m47s7-part2.exit"); [ "$rc" = 0 ] && { echo "GREEN from the tests on"; echo DONE; exit 0; }
fi
grep -q '^==== tests' "$L" && ! grep -q '^==== viper lint' "$L" || { echo "not stopped at the tests stage: nothing started"; echo DONE; exit 1; }
nf=$(grep -c '^FAIL' "$L"); nt=$(grep -A1 '^FAIL' "$L" | grep -c 'Silicon did not finish within'); grep -A1 '^FAIL' "$L" | head -20
[ "$nf" != 0 ] && [ "$nf" = "$nt" ] || { echo "OTHER FAILURES ($nf failed, $nt time limits): nothing started"; echo DONE; exit 1; }
patch "$B/m47s7-part3.sh" 1 1; part m47s7-part3
# the single tests come LAST: any harness run empties build/vpr, which the Viper lint reads
T=$(grep '^FAIL' "$L" | awk '{print $2}' | sort -u | tr '\n' ' '); docker exec $C bash -c "cd /work/cerastes && python3 scripts/run_tests.py -v -j 1 $T > build/m47s7-solo.log 2>&1; echo \$? > build/m47s7-solo.exit"
echo "$(date -u +%FT%TZ) alone, $T: exit $(cat "$B/m47s7-solo.exit"): $(tail -1 "$B/m47s7-solo.log")"; echo DONE
