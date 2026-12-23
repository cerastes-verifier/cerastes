#!/usr/bin/env bash
# m47s3-rest.sh (runs on the box, detached): when our full check ends red and its ONLY failing results are the named test's, run check.sh's later stages on their own (check.sh stops at a red
# tests stage), then the named test alone, both modes. Anything else: do nothing and say so. One instance (flock).
set -uo pipefail
B="$HOME/cerastes-m4.7/base/build"; R="$HOME/cerastes-m4.7/base"
T=tests/memory/negative/heldgroup_lend_strcpy_into_range_param_wrong.c
exec 9> "$B/m47s3-rest.lock"
flock -n 9 || { echo "another instance runs"; exit 2; }
echo $$ > "$B/m47s3-rest.pid"
until [ -e "$B/m47s3-check.exit" ]; do sleep 60; done
rc=$(cat "$B/m47s3-check.exit")
echo "$(date -u +%FT%TZ) the check ended with exit $rc"
grep '^FAIL' "$B/m47s3-check.log"
if [ "$rc" = 0 ]; then echo "GREEN: nothing to do"; exit 0; fi
if grep '^FAIL' "$B/m47s3-check.log" | grep -qv "^FAIL  $T "; then echo "OTHER FAILURES: nothing started"; exit 1; fi
grep -q '^==== tests' "$B/m47s3-check.log" && ! grep -q '^==== viper lint' "$B/m47s3-check.log" || { echo "not stopped at the tests stage: nothing started"; exit 1; }
hm=$(date -u +%H%M); jobs=24
if [ $((10#$hm)) -ge 2100 ] || [ $((10#$hm)) -lt 430 ]; then jobs=64; fi
python3 - "$R/scripts/check.sh" "$B/m47s3-rest-stages.sh" <<'PY'
import sys
t = open(sys.argv[1]).read()
def once(old, new):
    global t
    assert t.count(old) == 1, old
    t = t.replace(old, new)
once('  python3 scripts/run_tests.py --pr-base="$pr_base" ${long_flag:+"$long_flag"}\n', '  echo "not run here: see build/m47s3-check.log"\n')
once('if runs "harness self-test"; then', 'if false; then')
once("printf '\\ncheck.sh: all green\\n'", "printf '\\ncheck.sh, the stages after the tests (and lint, configuration): all green; tests and harness self-test: build/m47s3-check.log\\n'")
open(sys.argv[2], 'w').write(t)
PY
chmod +x "$B/m47s3-rest-stages.sh"
echo "$(date -u +%FT%TZ) the later stages start, $jobs jobs"
docker exec -e CERASTES_JOBS="$jobs" m4.7-s3-check bash -c 'cd /work/cerastes && CERASTES_LONG=1 build/m47s3-rest-stages.sh > build/m47s3-rest-stages.log 2>&1; echo $? > build/m47s3-rest-stages.exit'
echo "$(date -u +%FT%TZ) the later stages ended with exit $(cat "$B/m47s3-rest-stages.exit")"
docker exec -e CERASTES_JOBS=2 m4.7-s3-check bash -c "cd /work/cerastes && python3 scripts/run_tests.py -v -j 1 $T > build/m47s3-solo.log 2>&1; echo \$? > build/m47s3-solo.exit"
echo "$(date -u +%FT%TZ) the test alone: exit $(cat "$B/m47s3-solo.exit"): $(tail -1 "$B/m47s3-solo.log")"
rm -f "$B/m47s3-rest-stages.sh"
echo DONE
