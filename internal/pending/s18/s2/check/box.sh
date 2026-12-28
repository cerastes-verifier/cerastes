#!/usr/bin/env bash
# boxcheck.sh look|prep|boot|update|run|status|fetch|clean: the joint full check of S15 session 3 and M4.5e3 session 2 on the box, detached, in the lane M4.5e3 handed over
# ~/cerastes-s18/base and our container s18-check.  After the script of the same name of the session before (see the README).
#   look                             read only: load, memory, disk, containers, zombies, lanes
#   prep   [ref]                     the lane (a clone from GitHub, made if absent) at <ref>'s commit, brought over in a bundle; no container yet
#   boot   [build-jobs] [memory]     starts the container s18-check and the FULL scripts/bootstrap.sh in it (24 build jobs, 160g); returns at once
#   update [ref]                     the lane at <ref>'s new commit, with the container idle
#   run    [ref] [jobs] [maxload]    CERASTES_LONG=1 scripts/check.sh in the container (24 jobs; not above load <maxload>, 100); returns at once.
#                                    check.sh's own build stage runs `bootstrap.sh --build-only`, so what changed since `boot` is built there.
#   status                           where things stand (read only)
#   fetch                            copies the logs and the exit files to $SB/
#   clean                            removes the container s18-check, the lane ~/cerastes-s18 and the local bundle (run fetch first)
# <ref> is a branch of $W (default refs/heads/s18); the bundle needs a ref's name, and nothing is written to $W's git.
set -euo pipefail

W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s2
B=matt@clang4.cpp.al
SSH=(ssh -o BatchMode=yes -o ConnectTimeout=20 -i /home/matt/.ssh/id_rsa)
SCP=(scp -q -o BatchMode=yes -o ConnectTimeout=20 -i /home/matt/.ssh/id_rsa)
NAME=s18-check
SB=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s2/edg-backend-check/box
IMAGE=cerastes-e1d:26.04

die() { printf 'boxcheck.sh: %s\n' "$*" >&2; exit 1; }
box() { "${SSH[@]}" "$B" bash -s -- "$@"; }

full_ref() { git -C "$W" rev-parse --verify --symbolic-full-name "${1:-refs/heads/s18}"; }
commit_of() { git -C "$W" rev-parse --verify "$1^{commit}"; }

# What every step that changes the lane or starts work needs, on the box: the container is ours and does nothing but sleep.
# (positive identification: every process in it is docker's init or `sleep infinity`)
# shellcheck disable=SC2016
IDLE='
ours_and_idle() {
  local src others
  src=$(docker inspect -f "{{range .Mounts}}{{.Source}}{{end}}" s18-check)
  [[ "$src" == "$HOME/cerastes-s18/base" ]] || { echo "s18-check mounts $src, not our lane" >&2; return 1; }
  [[ "$(docker inspect -f "{{.State.Running}} {{.HostConfig.Init}}" s18-check)" == "true true" ]] || { echo "s18-check is not running with an init" >&2; return 1; }
  others=$(docker top s18-check -eo pid,args | tail -n +2 | grep -Ev "^ *[0-9]+ +(/sbin/docker-init -- sleep infinity|sleep infinity)\$" || true)
  [[ -z "$others" ]] || { echo "s18-check is busy:" >&2; head -10 <<<"$others" >&2; return 1; }
}
'

# The bundle of $1 (a full ref) at commit $2, copied into the lane's directory; none when origin/main already holds the commit.
send_bundle() {
  local ref=$1 C=$2 sub pin
  mkdir -p "$SB"
  # a submodule pin that no remote branch holds would need a bundle of its own: not done here, stop
  for sub in third_party/edg third_party/vlibc third_party/silicon; do
    pin=$(git -C "$W" ls-tree "$C" "$sub" | awk '{print $3}')
    [[ -n "$(git -C "$W/$sub" branch -r --contains "$pin")" ]] || die "$sub: the pin $pin is on no remote branch"
  done
  "${SSH[@]}" "$B" 'mkdir -p ~/cerastes-s18 && rm -f ~/cerastes-s18/s18.bundle'
  rm -f "$SB/s18.bundle"
  if ! git -C "$W" merge-base --is-ancestor "$C" refs/remotes/origin/main; then
    git -C "$W" bundle create -q "$SB/s18.bundle" '^refs/remotes/origin/main' "$ref"
    "${SCP[@]}" "$SB/s18.bundle" "$B:cerastes-s18/s18.bundle"
  fi
}

# Run on the box: $1 ref, $2 commit.  Leaves the lane detached at the commit, clean, submodules at their pins.
# shellcheck disable=SC2016
CHECKOUT='
checkout_lane() {
  local ref=$1 C=$2 D=$HOME/cerastes-s18 L=$HOME/cerastes-s18/base
  [[ -d $L/.git ]] || git clone -q https://github.com/cerastes-verifier/cerastes "$L"
  git -C "$L" fetch -q origin
  if [[ -e $D/s18.bundle ]]; then git -C "$L" fetch -q "$D/s18.bundle" "+$ref:refs/heads/s18-check"; fi
  git -C "$L" checkout -q --detach "$C"
  git -C "$L" submodule sync -q --recursive
  git -C "$L" submodule update -q --init --recursive
  rm -f "$D/s18.bundle"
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
docker ps -a --filter name='^s18-check$' --format 'ours: {{.Names}} {{.Status}}'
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
[[ -z "\$(docker ps -aq --filter name='^s18-check\$')" ]] || { echo "s18-check exists: use update" >&2; exit 1; }
checkout_lane "\$1" "\$2"
EOF
  ;;

boot)
  J=${2:-24}; M=${3:-160g}
  box "$J" "$M" "$NAME" "$IMAGE" <<'EOF'
set -euo pipefail
J=$1 M=$2 NAME=$3 IMAGE=$4 L=$HOME/cerastes-s18/base
[[ -d $L/.git ]] || { echo "no lane: run prep" >&2; exit 1; }
[[ -z "$(git -C "$L" status --porcelain)" ]] || { echo "the lane is not clean" >&2; exit 1; }
[[ -z "$(docker ps -aq --filter name="^$NAME\$")" ]] || { echo "a container $NAME exists already" >&2; exit 1; }
date -u; uptime; free -g; df -h ~; docker ps --format '{{.Names}}\t{{.Status}}'
mkdir -p "$L/build"
rm -f "$L"/build/s18-*
cat /proc/sys/kernel/random/boot_id > "$L/build/s18-boot-id"
docker run -d --init --memory "$M" --name "$NAME" -v "$L:/work/cerastes" -e CERASTES_CI_PROFILE=ubuntu-26.04 "$IMAGE" sleep infinity
[[ "$(docker inspect -f '{{.HostConfig.Init}}' "$NAME")" == true ]] || { echo "$NAME has no init" >&2; exit 1; }
# a new lane has no tools: the full bootstrap
docker exec -d -e CERASTES_BUILD_JOBS="$J" "$NAME" bash -c 'cd /work/cerastes && { date -u +%FT%TZ > build/s18-boot-start; scripts/bootstrap.sh > build/s18-boot.log 2>&1; }; echo $? > build/s18-boot.exit; date -u +%FT%TZ >> build/s18-boot.exit'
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
  J=${3:-24}; MAXLOAD=${4:-100}
  box "$C" "$J" "$MAXLOAD" <<EOF
set -euo pipefail
$IDLE
C=\$1 J=\$2 MAXLOAD=\$3 L=\$HOME/cerastes-s18/base
[[ "\$(git -C "\$L" rev-parse HEAD)" == "\$C" ]] || { echo "the lane is not at \$C: run update" >&2; exit 1; }
[[ -z "\$(git -C "\$L" status --porcelain)" ]] || { echo "the lane is not clean" >&2; exit 1; }
[[ "\$(head -1 "\$L/build/s18-boot.exit" 2>/dev/null)" == 0 ]] || { echo "the bootstrap has not ended with 0" >&2; exit 1; }
[[ ! -e "\$L/build/s18-check.log" ]] || { echo "a check ran already (build/s18-check.log): fetch it and move it away first" >&2; exit 1; }
ours_and_idle
date -u; uptime; free -g; df -h ~; docker ps --format '{{.Names}}\t{{.Status}}'
load=\$(cut -d. -f1 /proc/loadavg)
(( load <= MAXLOAD )) || { echo "load \$load is above \$MAXLOAD: not started" >&2; exit 1; }
hour=\$((10#\$(date -u +%H)))
if (( J > 24 && hour >= 5 && hour < 21 )); then echo "more than 24 jobs outside 21:00 to 05:00 UTC: not started" >&2; exit 1; fi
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
docker exec -d -e CERASTES_CHECK_KEEP_GOING=1 -e CERASTES_JOBS="\$J" s18-check bash -c 'cd /work/cerastes && { date -u +%FT%TZ > build/s18-start; set -o pipefail; CERASTES_LONG=1 scripts/check.sh 2>&1 | python3 -u build/s18-stamp.py > build/s18-check.log; }; echo \$? > build/s18-check.exit; date -u +%FT%TZ >> build/s18-check.exit'
echo "started the check at \$C with \$J jobs"
EOF
  ;;

part)
  # part <part> <jobs> [ref]: one part of the check, detached; log build/s18-<part>.log, exit and end time build/s18-<part>.exit
  P=${2:?part}; J=${3:?jobs}; C=$(commit_of "${4:-67c4f6525e92e4f8fdf6485df4b19452f75fdb7f}")
  [[ "$P" == long || "$P" == static || "$P" =~ ^tests-[1-7]-of-7$ ]] || die "not a part of this machine: $P"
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
  box <<'EOF'
set -u
L=$HOME/cerastes-s18/base
date -u; uptime; free -g | head -2
[[ -d $L ]] || { echo "no lane"; exit 0; }
git -C "$L" log -1 --oneline
printf 'boot id at start %s, now %s\n' "$(cat "$L/build/s18-boot-id" 2>/dev/null)" "$(cat /proc/sys/kernel/random/boot_id)"
docker ps --format '{{.Names}}\t{{.Status}}'
if [[ -n "$(docker ps -aq --filter name='^s18-check$')" ]]; then
  docker stats --no-stream --format '{{.Name}} cpu {{.CPUPerc}} mem {{.MemUsage}} pids {{.PIDs}}' s18-check
  docker inspect -f 'init {{.HostConfig.Init}} running {{.State.Running}} oom-killed {{.State.OOMKilled}}' s18-check
  # the cgroup's own count of kills for memory: a child killed inside the container does not set docker's flag
  docker exec s18-check sh -c 'grep -E "^oom" /sys/fs/cgroup/memory.events; printf "memory peak "; cat /sys/fs/cgroup/memory.peak' | tr '\n' ' '; echo
else
  echo "no container s18-check"
fi
for k in boot check; do
  [[ -e $L/build/s18-$k.exit ]] && printf '%s: exit and end %s\n' "$k" "$(tr '\n' ' ' < "$L/build/s18-$k.exit")"
done
[[ -e $L/build/s18-boot-start ]] && printf 'boot started %s\n' "$(cat "$L/build/s18-boot-start")"
[[ -e $L/build/s18-start ]] && printf 'check started %s\n' "$(cat "$L/build/s18-start")"
for log in "$L"/build/s18-long.log "$L"/build/s18-static.log "$L"/build/s18-tests-*.log; do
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
  grep '^==== ' "$log"
  printf 'PASS lines %s, FAIL lines %s\n' "$(grep -c '^PASS' "$log")" "$(grep -c '^FAIL' "$log")"
  # every FAIL block: the FAIL line and the indented lines after it
  awk '/^FAIL/ { on = 1; print; next } on && /^      / { print; next } { on = 0 }' "$log"
  grep -E 'passed, [0-9]+ failed|check\.sh:|^END ' "$log" | tail -20
  echo '--- tail'; tail -5 "$log"
elif [[ -e $L/build/s18-boot.log ]]; then
  echo '--- boot log tail'; tail -15 "$L/build/s18-boot.log"
fi
EOF
  ;;

fetch)
  mkdir -p "$SB"
  for f in boot.log boot.exit boot-start boot-id {long,tests-{1,2,3,4,5,6,7}-of-7}.{log,exit,start}; do
    "${SCP[@]}" "$B:cerastes-s18/base/build/s18-$f" "$SB/s18-$f" || printf 'boxcheck.sh: s18-%s was not copied\n' "$f" >&2
  done
  ls -l "$SB"
  ;;

clean)
  box <<'EOF'
set -euo pipefail
D=$HOME/cerastes-s18
if [[ -n "$(docker ps -aq --filter name='^s18-check$')" ]]; then
  src=$(docker inspect -f '{{range .Mounts}}{{.Source}}{{end}}' s18-check)
  [[ "$src" == "$D/base" ]] || { echo "s18-check mounts $src, not our lane: not removed" >&2; exit 1; }
  docker rm -f s18-check
fi
rm -rf "$D"
docker ps -a --filter name='^s18-check$' --format 'left: {{.Names}}'
ls -d ~/cerastes*
printf 'zombies %s, of user matt %s\n' "$(ps -eo stat=,user= | awk '$1 ~ /^Z/' | wc -l)" "$(ps -eo stat=,user= | awk '$1 ~ /^Z/ && $2 == "matt"' | wc -l)"
df -h ~
EOF
  rm -f "$SB"/*.bundle
  ;;

*)
  die "usage: box.sh look|prep|boot|update|run|part|smoke|status|fetch|clean"
  ;;
esac
