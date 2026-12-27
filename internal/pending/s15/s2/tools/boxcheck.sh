#!/usr/bin/env bash
# boxcheck.sh look|prep|boot|update|run|rest|status|fetch|clean: the joint full check (S14 session 2 and S15 session 2) on the box, detached, in our lane
# ~/cerastes-s15/base and our container s15-check.  From S14's script of the same name (never run there).
#   look                             read only: load, memory, disk, containers, zombies, lanes
#   prep   [ref]                     the lane (a clone from GitHub, made if absent) at <ref>'s commit, brought over in a bundle; no container yet
#   boot   [build-jobs] [memory]     starts the container s15-check and the FULL scripts/bootstrap.sh in it (24 build jobs, 160g); returns at once
#   update [ref]                     the lane at <ref>'s new commit, with the container idle
#   run    [ref] [jobs] [maxload]    CERASTES_LONG=1 scripts/check.sh in the container (48 jobs; not above load <maxload>, 100); returns at once.
#                                    check.sh's own build stage runs `bootstrap.sh --build-only`, so what changed since `boot` is built there.
#   rest   [jobs]                    only after a red tests stage: check.sh's later stages on the same build and build/vpr, THEN the failed tests
#                                    alone (-j 1; a rerun empties build/vpr, so it comes last); returns at once
#   status                           where things stand (read only)
#   fetch                            copies the logs and the exit files to $S/box/
#   clean                            removes the container s15-check, the lane ~/cerastes-s15 and the local bundle (run fetch first)
# <ref> is a branch of $W (default refs/heads/s15); the bundle needs a ref's name, and nothing is written to $W's git.
set -euo pipefail

W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15
S=$W/build/s15/s2
B=matt@clang4.cpp.al
SSH=(ssh -o BatchMode=yes -o ConnectTimeout=20 -i /home/matt/.ssh/id_rsa)
SCP=(scp -q -o BatchMode=yes -o ConnectTimeout=20 -i /home/matt/.ssh/id_rsa)
NAME=s15-check
IMAGE=cerastes-e1d:26.04

die() { printf 'boxcheck.sh: %s\n' "$*" >&2; exit 1; }
box() { "${SSH[@]}" "$B" bash -s -- "$@"; }

full_ref() { git -C "$W" rev-parse --verify --symbolic-full-name "${1:-refs/heads/s15}"; }
commit_of() { git -C "$W" rev-parse --verify "$1^{commit}"; }

# What every step that changes the lane or starts work needs, on the box: the container is ours and does nothing but sleep.
# (positive identification: every process in it is docker's init or `sleep infinity`)
# shellcheck disable=SC2016
IDLE='
ours_and_idle() {
  local src others
  src=$(docker inspect -f "{{range .Mounts}}{{.Source}}{{end}}" s15-check)
  [[ "$src" == "$HOME/cerastes-s15/base" ]] || { echo "s15-check mounts $src, not our lane" >&2; return 1; }
  [[ "$(docker inspect -f "{{.State.Running}} {{.HostConfig.Init}}" s15-check)" == "true true" ]] || { echo "s15-check is not running with an init" >&2; return 1; }
  others=$(docker top s15-check -eo pid,args | tail -n +2 | grep -Ev "^ *[0-9]+ +(/sbin/docker-init -- sleep infinity|sleep infinity)\$" || true)
  [[ -z "$others" ]] || { echo "s15-check is busy:" >&2; head -10 <<<"$others" >&2; return 1; }
}
'

# The bundle of $1 (a full ref) at commit $2, copied into the lane's directory; none when origin/main already holds the commit.
send_bundle() {
  local ref=$1 C=$2 sub pin
  mkdir -p "$S/box"
  # a submodule pin that no remote branch holds would need a bundle of its own: not done here, stop
  for sub in third_party/edg third_party/vlibc third_party/silicon; do
    pin=$(git -C "$W" ls-tree "$C" "$sub" | awk '{print $3}')
    [[ -n "$(git -C "$W/$sub" branch -r --contains "$pin")" ]] || die "$sub: the pin $pin is on no remote branch"
  done
  "${SSH[@]}" "$B" 'mkdir -p ~/cerastes-s15 && rm -f ~/cerastes-s15/s15.bundle'
  rm -f "$S/box/s15.bundle"
  if ! git -C "$W" merge-base --is-ancestor "$C" refs/remotes/origin/main; then
    git -C "$W" bundle create -q "$S/box/s15.bundle" '^refs/remotes/origin/main' "$ref"
    "${SCP[@]}" "$S/box/s15.bundle" "$B:cerastes-s15/s15.bundle"
  fi
}

# Run on the box: $1 ref, $2 commit.  Leaves the lane detached at the commit, clean, submodules at their pins.
# shellcheck disable=SC2016
CHECKOUT='
checkout_lane() {
  local ref=$1 C=$2 D=$HOME/cerastes-s15 L=$HOME/cerastes-s15/base
  [[ -d $L/.git ]] || git clone -q https://github.com/cerastes-verifier/cerastes "$L"
  git -C "$L" fetch -q origin
  if [[ -e $D/s15.bundle ]]; then git -C "$L" fetch -q "$D/s15.bundle" "+$ref:refs/heads/s15-check"; fi
  git -C "$L" checkout -q --detach "$C"
  git -C "$L" submodule sync -q --recursive
  git -C "$L" submodule update -q --init --recursive
  rm -f "$D/s15.bundle"
  git -C "$L" log -1 --oneline
  git -C "$L" submodule status --recursive
  [[ "$(git -C "$L" rev-parse HEAD)" == "$C" ]] || { echo "HEAD is not $C" >&2; return 1; }
  [[ -z "$(git -C "$L" status --porcelain)" ]] || { git -C "$L" status --short | head; echo "the lane is not clean" >&2; return 1; }
  if git -C "$L" submodule status --recursive | grep -q "^[-+U]"; then echo "a submodule is not at its pin" >&2; return 1; fi
  echo "lane ready at $C"
}
'

cmd=${1:-}
case $cmd in
look)
  box <<'EOF'
set -u
date -u; cat /proc/sys/kernel/random/boot_id; uptime; nproc; free -g; df -h ~
docker ps --format '{{.Names}}\t{{.Image}}\t{{.Status}}'
docker ps -a --filter name='^s15-check$' --format 'ours: {{.Names}} {{.Status}}'
printf 'zombies %s, of user matt %s\n' "$(ps -eo stat=,user= | awk '$1 ~ /^Z/' | wc -l)" "$(ps -eo stat=,user= | awk '$1 ~ /^Z/ && $2 == "matt"' | wc -l)"
ls -d ~/cerastes*
EOF
  ;;

prep)
  ref=$(full_ref "${2:-}"); C=$(commit_of "$ref")
  send_bundle "$ref" "$C"
  box "$ref" "$C" <<EOF
set -euo pipefail
$CHECKOUT
[[ -z "\$(docker ps -aq --filter name='^s15-check\$')" ]] || { echo "s15-check exists: use update" >&2; exit 1; }
checkout_lane "\$1" "\$2"
EOF
  ;;

boot)
  J=${2:-24}; M=${3:-160g}
  box "$J" "$M" "$NAME" "$IMAGE" <<'EOF'
set -euo pipefail
J=$1 M=$2 NAME=$3 IMAGE=$4 L=$HOME/cerastes-s15/base
[[ -d $L/.git ]] || { echo "no lane: run prep" >&2; exit 1; }
[[ -z "$(git -C "$L" status --porcelain)" ]] || { echo "the lane is not clean" >&2; exit 1; }
[[ -z "$(docker ps -aq --filter name="^$NAME\$")" ]] || { echo "a container $NAME exists already" >&2; exit 1; }
date -u; uptime; free -g; df -h ~; docker ps --format '{{.Names}}\t{{.Status}}'
mkdir -p "$L/build"
rm -f "$L"/build/s15-*
cat /proc/sys/kernel/random/boot_id > "$L/build/s15-boot-id"
docker run -d --init --memory "$M" --name "$NAME" -v "$L:/work/cerastes" -e CERASTES_CI_PROFILE=ubuntu-26.04 "$IMAGE" sleep infinity
[[ "$(docker inspect -f '{{.HostConfig.Init}}' "$NAME")" == true ]] || { echo "$NAME has no init" >&2; exit 1; }
# a new lane has no tools: the full bootstrap
docker exec -d -e CERASTES_BUILD_JOBS="$J" "$NAME" bash -c 'cd /work/cerastes && { date -u +%FT%TZ > build/s15-boot-start; scripts/bootstrap.sh > build/s15-boot.log 2>&1; }; echo $? > build/s15-boot.exit; date -u +%FT%TZ >> build/s15-boot.exit'
echo "started $NAME: full bootstrap, $J build jobs, $M"
EOF
  ;;

update)
  ref=$(full_ref "${2:-}"); C=$(commit_of "$ref")
  send_bundle "$ref" "$C"
  box "$ref" "$C" <<EOF
set -euo pipefail
$IDLE
$CHECKOUT
ours_and_idle
checkout_lane "\$1" "\$2"
EOF
  ;;

run)
  ref=$(full_ref "${2:-}"); C=$(commit_of "$ref")
  J=${3:-48}; MAXLOAD=${4:-100}
  box "$C" "$J" "$MAXLOAD" <<EOF
set -euo pipefail
$IDLE
C=\$1 J=\$2 MAXLOAD=\$3 L=\$HOME/cerastes-s15/base
[[ "\$(git -C "\$L" rev-parse HEAD)" == "\$C" ]] || { echo "the lane is not at \$C: run update" >&2; exit 1; }
[[ -z "\$(git -C "\$L" status --porcelain)" ]] || { echo "the lane is not clean" >&2; exit 1; }
[[ "\$(head -1 "\$L/build/s15-boot.exit" 2>/dev/null)" == 0 ]] || { echo "the bootstrap has not ended with 0" >&2; exit 1; }
[[ ! -e "\$L/build/s15-check.log" ]] || { echo "a check ran already (build/s15-check.log): fetch it and move it away first" >&2; exit 1; }
ours_and_idle
date -u; uptime; free -g; df -h ~; docker ps --format '{{.Names}}\t{{.Status}}'
load=\$(cut -d. -f1 /proc/loadavg)
(( load <= MAXLOAD )) || { echo "load \$load is above \$MAXLOAD: not started" >&2; exit 1; }
hour=\$((10#\$(date -u +%H)))
if (( J > 24 && hour >= 5 && hour < 21 )); then echo "more than 24 jobs outside 21:00 to 05:00 UTC: not started" >&2; exit 1; fi
cat > "\$L/build/s15-stamp.py" <<'PY'
"""s15-stamp.py: copies stdin to stdout line by line; a stage line of check.sh (\`==== name\`) gets the time (UTC) at its end."""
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
cat /proc/sys/kernel/random/boot_id > "\$L/build/s15-boot-id"
docker exec -d -e CERASTES_CHECK_KEEP_GOING=1 -e CERASTES_JOBS="\$J" s15-check bash -c 'cd /work/cerastes && { date -u +%FT%TZ > build/s15-start; set -o pipefail; CERASTES_LONG=1 scripts/check.sh 2>&1 | python3 -u build/s15-stamp.py > build/s15-check.log; }; echo \$? > build/s15-check.exit; date -u +%FT%TZ >> build/s15-check.exit'
echo "started the check at \$C with \$J jobs"
EOF
  ;;

rest)
  J=${2:-24}
  box "$J" <<EOF
set -euo pipefail
$IDLE
J=\$1 L=\$HOME/cerastes-s15/base
log=\$L/build/s15-check.log
[[ -s \$L/build/s15-check.exit ]] || { echo "the check has not ended" >&2; exit 1; }
[[ "\$(head -1 "\$L/build/s15-check.exit")" != 0 ]] || { echo "the check is green: nothing to do" >&2; exit 1; }
grep -q '^==== tests' "\$log" && ! grep -q '^==== viper lint' "\$log" || { echo "the check did not stop at the tests stage: nothing started" >&2; exit 1; }
[[ ! -e \$L/build/s15-rest.log ]] || { echo "rest ran already" >&2; exit 1; }
ours_and_idle
date -u; uptime; printf 'FAIL lines of the check: %s\n' "\$(grep -c '^FAIL' "\$log")"
python3 - "\$L/scripts/check.sh" "\$L/build/s15-rest-stages.sh" <<'PY'
import sys
t = open(sys.argv[1]).read()


def once(old, new):
    global t
    assert t.count(old) == 1, old
    t = t.replace(old, new)


once('  python3 scripts/run_tests.py --pr-base="\$pr_base" \${long_flag:+"\$long_flag"}\\n', '  echo "not run here: see build/s15-check.log"\\n')
once('if runs "harness self-test"; then', 'if false; then')
once("printf '\\\\ncheck.sh: all green\\\\n'", "printf '\\\\ncheck.sh, the stages after the tests (with the trees, build, lint and configuration): green; tests and harness self-test: build/s15-check.log\\\\n'")
open(sys.argv[2], 'w').write(t)
PY
chmod +x "\$L/build/s15-rest-stages.sh"
# the failed tests alone come LAST; an empty list runs nothing (run_tests.py with no path would run everything)
cat > "\$L/build/s15-rest.sh" <<'REST'
#!/usr/bin/env bash
set -uo pipefail
cd /work/cerastes
echo "\$(date -u +%FT%TZ) the later stages start"
CERASTES_LONG=1 build/s15-rest-stages.sh 2>&1 | python3 -u build/s15-stamp.py > build/s15-rest-stages.log
rc=\$?
echo "\$rc" > build/s15-rest-stages.exit
echo "\$(date -u +%FT%TZ) the later stages ended with exit \$rc"
files=()
while IFS= read -r f; do
  if [[ -f "\$f" && ( "\$f" == tests/* || "\$f" == doc/* ) ]]; then files+=("\$f"); else echo "not a test file, not rerun: \$f"; fi
done < <(grep '^FAIL' build/s15-check.log | awk '{print \$2}' | sort -u)
if (( \${#files[@]} == 0 )); then
  echo "no failed test file: nothing rerun"
else
  python3 scripts/run_tests.py -v -j 1 "\${files[@]}" > build/s15-solo.log 2>&1
  rc=\$?
  echo "\$rc" > build/s15-solo.exit
  echo "\$(date -u +%FT%TZ) alone, \${files[*]}: exit \$rc: \$(tail -1 build/s15-solo.log)"
fi
echo DONE
REST
chmod +x "\$L/build/s15-rest.sh"
docker exec -d -e CERASTES_JOBS="\$J" s15-check bash -c 'cd /work/cerastes && build/s15-rest.sh > build/s15-rest.log 2>&1'
echo "started the later stages with \$J jobs"
EOF
  ;;

status)
  box <<'EOF'
set -u
L=$HOME/cerastes-s15/base
date -u; uptime; free -g | head -2
[[ -d $L ]] || { echo "no lane"; exit 0; }
git -C "$L" log -1 --oneline
printf 'boot id at start %s, now %s\n' "$(cat "$L/build/s15-boot-id" 2>/dev/null)" "$(cat /proc/sys/kernel/random/boot_id)"
docker ps --format '{{.Names}}\t{{.Status}}'
if [[ -n "$(docker ps -aq --filter name='^s15-check$')" ]]; then
  docker stats --no-stream --format '{{.Name}} cpu {{.CPUPerc}} mem {{.MemUsage}} pids {{.PIDs}}' s15-check
  docker inspect -f 'init {{.HostConfig.Init}} running {{.State.Running}} oom-killed {{.State.OOMKilled}}' s15-check
  # the cgroup's own count of kills for memory: a child killed inside the container does not set docker's flag
  docker exec s15-check sh -c 'grep -E "^oom" /sys/fs/cgroup/memory.events; printf "memory peak "; cat /sys/fs/cgroup/memory.peak' | tr '\n' ' '; echo
else
  echo "no container s15-check"
fi
for k in boot check rest-stages solo; do
  [[ -e $L/build/s15-$k.exit ]] && printf '%s: exit and end %s\n' "$k" "$(tr '\n' ' ' < "$L/build/s15-$k.exit")"
done
[[ -e $L/build/s15-boot-start ]] && printf 'boot started %s\n' "$(cat "$L/build/s15-boot-start")"
[[ -e $L/build/s15-start ]] && printf 'check started %s\n' "$(cat "$L/build/s15-start")"
log=$L/build/s15-check.log
if [[ -e $log ]]; then
  grep '^==== ' "$log"
  printf 'PASS lines %s, FAIL lines %s\n' "$(grep -c '^PASS' "$log")" "$(grep -c '^FAIL' "$log")"
  # every FAIL block: the FAIL line and the indented lines after it
  awk '/^FAIL/ { on = 1; print; next } on && /^      / { print; next } { on = 0 }' "$log"
  grep -E 'passed, [0-9]+ failed|check\.sh:|^END ' "$log" | tail -20
  echo '--- tail'; tail -5 "$log"
elif [[ -e $L/build/s15-boot.log ]]; then
  echo '--- boot log tail'; tail -15 "$L/build/s15-boot.log"
fi
if [[ -e $L/build/s15-rest.log ]]; then
  echo '--- rest'; cat "$L/build/s15-rest.log"; grep -E '^==== |check\.sh|passed, [0-9]+ failed' "$L/build/s15-rest-stages.log" 2>/dev/null | tail -20
fi
EOF
  ;;

fetch)
  mkdir -p "$S/box"
  for f in boot.log boot.exit boot-start check.log check.exit boot-id start rest.log rest-stages.log rest-stages.exit solo.log solo.exit; do
    "${SCP[@]}" "$B:cerastes-s15/base/build/s15-$f" "$S/box/s15-$f" || printf 'boxcheck.sh: s15-%s was not copied\n' "$f" >&2
  done
  ls -l "$S/box"
  ;;

clean)
  box <<'EOF'
set -euo pipefail
D=$HOME/cerastes-s15
if [[ -n "$(docker ps -aq --filter name='^s15-check$')" ]]; then
  src=$(docker inspect -f '{{range .Mounts}}{{.Source}}{{end}}' s15-check)
  [[ "$src" == "$D/base" ]] || { echo "s15-check mounts $src, not our lane: not removed" >&2; exit 1; }
  docker rm -f s15-check
fi
rm -rf "$D"
docker ps -a --filter name='^s15-check$' --format 'left: {{.Names}}'
ls -d ~/cerastes*
printf 'zombies %s, of user matt %s\n' "$(ps -eo stat=,user= | awk '$1 ~ /^Z/' | wc -l)" "$(ps -eo stat=,user= | awk '$1 ~ /^Z/ && $2 == "matt"' | wc -l)"
df -h ~
EOF
  rm -f "$S"/box/*.bundle
  ;;

*)
  die "usage: boxcheck.sh look|prep|boot|update|run|rest|status|fetch|clean"
  ;;
esac
