"""mkbox.py SRC DST BOXDIR: a copy of tools/boxcheck-joint.sh with `part`, `smoke` and per-part status."""
import sys

src, dst, boxdir = sys.argv[1:4]
t = open(src, encoding='utf-8').read()


def rep(old, new, count=1):
    global t
    assert t.count(old) == count, (old, t.count(old))
    t = t.replace(old, new)


# own output directory for bundles and fetched logs
t = t.replace('"$S/box"', '"$SB"').replace('$S/box/', '$SB/').replace('"$S"/box/', '"$SB"/')
rep('NAME=s18-check\n', 'NAME=s18-check\nSB=' + boxdir + '\n')

PART = r'''part)
  # part <part> <jobs> [ref]: one part of the check, detached; log build/s18-<part>.log, exit and end time build/s18-<part>.exit
  P=${2:?part}; J=${3:?jobs}; ref=$(full_ref "${4:-}"); C=$(commit_of "$ref")
  [[ "$P" == long || "$P" =~ ^tests-[1-7]-of-7$ ]] || die "not a part of this machine: $P"
  [[ "$J" =~ ^[1-9][0-9]*$ ]] || die "not a job count: $J"
  LONG=0; [[ "$P" != long ]] || LONG=1
  box "$C" "$J" "$P" "$LONG" <<EOF
set -euo pipefail
$IDLE
C=\$1 J=\$2 P=\$3 LONG=\$4 L=\$HOME/cerastes-s18/base
[[ "\$(git -C "\$L" rev-parse HEAD)" == "\$C" ]] || { echo "the lane is not at \$C: run update" >&2; exit 1; }
[[ -z "\$(git -C "\$L" status --porcelain)" ]] || { echo "the lane is not clean" >&2; exit 1; }
[[ "\$(head -1 "\$L/build/s18-boot.exit" 2>/dev/null)" == 0 ]] || { echo "the bootstrap has not ended with 0" >&2; exit 1; }
[[ ! -e "\$L/build/s18-\$P.log" ]] || { echo "part \$P ran already (build/s18-\$P.log)" >&2; exit 1; }
ours_and_idle
date -u; uptime; free -g; docker ps --format '{{.Names}}\t{{.Status}}' | grep -v '^drone-' || true
hour=\$((10#\$(date -u +%H)))
if (( J > 24 )) && { (( LONG == 1 )) || (( hour >= 5 && hour < 21 )); }; then echo "\$J jobs refused (part long, or inside 05:00 to 21:00 UTC)" >&2; exit 1; fi
cat > "\$L/build/s18-stamp.py" <<'PY'
"""s18-stamp.py: copies stdin to stdout line by line; a stage line of check.sh (\`==== name\`) gets the time (UTC) at its end."""
import datetime
import sys

def now():
    return datetime.datetime.now(datetime.timezone.utc).strftime('%H:%M:%S')

for line in sys.stdin:
    if line.startswith('==== '):
        line = line.rstrip('\\n') + '  [' + now() + ']\\n'
    sys.stdout.write(line)
    sys.stdout.flush()
print('END [' + now() + ']')
PY
cat /proc/sys/kernel/random/boot_id > "\$L/build/s18-boot-id"
docker exec -d -e CERASTES_CHECK_KEEP_GOING=1 -e CERASTES_JOBS="\$J" -e CERASTES_CHECK_PART="\$P" -e CERASTES_LONG="\$LONG" -e PYTHONUNBUFFERED=1 s18-check bash -c 'cd /work/cerastes && { date -u +%FT%TZ > build/s18-\$CERASTES_CHECK_PART.start; set -o pipefail; scripts/check.sh 2>&1 | python3 -u build/s18-stamp.py > build/s18-\$CERASTES_CHECK_PART.log; }; echo \$? > build/s18-\$CERASTES_CHECK_PART.exit; date -u +%FT%TZ >> build/s18-\$CERASTES_CHECK_PART.exit'
echo "started part \$P at \$C with \$J jobs, CERASTES_LONG=\$LONG"
EOF
  ;;

smoke)
  # one small test file in both its modes, in the container (needs the bootstrap ended)
  box <<EOF
set -euo pipefail
$IDLE
ours_and_idle
L=\$HOME/cerastes-s18/base
[[ "\$(head -1 "\$L/build/s18-boot.exit" 2>/dev/null)" == 0 ]] || { echo "the bootstrap has not ended with 0" >&2; exit 1; }
docker exec s18-check bash -c 'cd /work/cerastes && timeout 1200 python3 scripts/run_tests.py -j 2 tests/scalar/abs_value.c'
git -C "\$L" log -1 --oneline
git -C "\$L" status --porcelain | head -3
EOF
  ;;

status)
'''
rep('\nstatus)\n', '\n' + PART)

rep('log=$L/build/s18-check.log\nif [[ -e $log ]]; then\n', r'''for log in "$L"/build/s18-long.log "$L"/build/s18-tests-*.log; do
  [[ -e $log ]] || continue
  p=${log##*/s18-}; p=${p%.log}
  echo "=== part $p: started $(cat "$L/build/s18-$p.start" 2>/dev/null), exit and end $(tr '\n' ' ' 2>/dev/null < "$L/build/s18-$p.exit")"
  grep '^==== ' "$log"
  printf 'PASS lines %s, FAIL lines %s\n' "$(grep -c '^PASS' "$log")" "$(grep -c '^FAIL' "$log")"
  awk '/^FAIL/ { on = 1; print; next } on && /^      / { print; next } { on = 0 }' "$log"
  grep -E 'passed, [0-9]+ failed|check\.sh:|^END ' "$log" | tail -20
  echo '--- tail'; tail -5 "$log"
done
log=$L/build/s18-check.log
if [[ -e $log ]]; then
''')
rep('for f in boot.log boot.exit boot-start check.log check.exit boot-id start; do',
    'for f in boot.log boot.exit boot-start boot-id {long,tests-{1,2,3,4,5,6,7}-of-7}.{log,exit,start}; do')
rep('usage: boxcheck.sh look|prep|boot|update|run|status|fetch|clean',
    'usage: box.sh look|prep|boot|update|run|part|smoke|status|fetch|clean')
open(dst, 'w', encoding='utf-8').write(t)
