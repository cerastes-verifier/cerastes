#!/usr/bin/env bash
# box-rest.sh (runs on the box, detached; from session 5's): when our full check ends red and EVERY failing result is a Silicon time limit, run check.sh's later stages on the same
# output (check.sh stops at a red tests stage), then those tests alone (-j 1). Read the lint's line: it must say as many files as the check's "files expected". Anything else: start nothing and say so. One instance (flock).
set -uo pipefail
R="$HOME/cerastes-m4.7/base"; B="$R/build"; C=m4.7-s6-check
exec 9> "$B/m47s6-rest.lock"
flock -n 9 || { echo "another instance runs"; exit 2; }
echo $$ > "$B/m47s6-rest.pid"
until [ -s "$B/m47s6-check.exit" ]; do sleep 30; done
rc=$(head -1 "$B/m47s6-check.exit")
echo "$(date -u +%FT%TZ) the check ended with exit $rc"
grep -A1 '^FAIL' "$B/m47s6-check.log"
if [ "$rc" = 0 ]; then echo "GREEN: nothing to do"; echo DONE; exit 0; fi
grep -q '^==== tests' "$B/m47s6-check.log" && ! grep -q '^==== viper lint' "$B/m47s6-check.log" || { echo "not stopped at the tests stage: nothing started"; echo DONE; exit 1; }
nf=$(grep -c '^FAIL' "$B/m47s6-check.log"); nt=$(grep -A1 '^FAIL' "$B/m47s6-check.log" | grep -c 'Silicon did not finish within')
if [ "$nf" = 0 ] || [ "$nf" != "$nt" ]; then echo "OTHER FAILURES ($nf failed, $nt time limits): nothing started"; echo DONE; exit 1; fi
python3 - "$R/scripts/check.sh" "$B/m47s6-rest-stages.sh" <<'PY'
import sys
t = open(sys.argv[1]).read()
def once(old, new):
    global t
    assert t.count(old) == 1, old
    t = t.replace(old, new)
once('  python3 scripts/run_tests.py --pr-base="$pr_base" ${long_flag:+"$long_flag"}\n', '  echo "not run here: see build/m47s6-check.log"\n')
once('if runs "harness self-test"; then', 'if false; then')
once("printf '\\ncheck.sh: all green\\n'", "printf '\\ncheck.sh, the stages after the tests (and lint, configuration): all green; tests and harness self-test: build/m47s6-check.log\\n'")
open(sys.argv[2], 'w').write(t)
PY
chmod +x "$B/m47s6-rest-stages.sh"
echo "$(date -u +%FT%TZ) the later stages start"
docker exec -e CERASTES_JOBS=24 $C bash -c 'cd /work/cerastes && CERASTES_LONG=1 build/m47s6-rest-stages.sh > build/m47s6-rest-stages.log 2>&1; echo $? > build/m47s6-rest-stages.exit'
echo "$(date -u +%FT%TZ) the later stages ended with exit $(cat "$B/m47s6-rest-stages.exit")"
# the single tests come LAST: any harness run empties build/vpr, which the Viper lint and the token table read (session 5 ran them first: the lint then read 2 files and was green)
T=$(grep '^FAIL' "$B/m47s6-check.log" | awk '{print $2}' | sort -u | tr '\n' ' ')
docker exec $C bash -c "cd /work/cerastes && python3 scripts/run_tests.py -v -j 1 $T > build/m47s6-solo.log 2>&1; echo \$? > build/m47s6-solo.exit"
echo "$(date -u +%FT%TZ) alone, $T: exit $(cat "$B/m47s6-solo.exit"): $(tail -1 "$B/m47s6-solo.log")"
echo DONE
