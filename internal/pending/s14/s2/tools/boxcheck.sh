#!/usr/bin/env bash
# boxcheck.sh look|prep|run|status|fetch|clean [ref] [jobs] [memory]: S14's full check on the box, detached, in our lane ~/cerastes-s14/base.
#   look                      read only: load, memory, disk, containers, zombies, lanes
#   prep   <ref>              the lane (a clone from GitHub, made if absent) at <ref>'s commit, brought over in a bundle
#   run    <ref> [jobs] [mem] starts container s14-check and the check (24 jobs, 100g); returns at once
#   status                    where the check stands
#   fetch                     copies the logs and the exit file to $S/box/
#   clean                     removes the container s14-check, the lane ~/cerastes-s14 and the local bundle (run fetch first)
# <ref> is a branch of $W (default refs/heads/s14); the bundle needs a ref's name, and nothing is written to $W's git.
set -euo pipefail

W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14
S=$W/build/s14/s2
B=matt@clang4.cpp.al
SSH=(ssh -o BatchMode=yes -i /home/matt/.ssh/id_rsa)
SCP=(scp -q -o BatchMode=yes -i /home/matt/.ssh/id_rsa)
NAME=s14-check
IMAGE=cerastes-e1d:26.04

die() { printf 'boxcheck.sh: %s\n' "$*" >&2; exit 1; }
box() { "${SSH[@]}" "$B" bash -s -- "$@"; }

full_ref() { git -C "$W" rev-parse --verify --symbolic-full-name "${1:-refs/heads/s14}"; }
commit_of() { git -C "$W" rev-parse --verify "$1^{commit}"; }

cmd=${1:-}
case $cmd in
look)
  box <<'EOF'
set -u
date -u; cat /proc/sys/kernel/random/boot_id; uptime; nproc; free -g; df -h ~
docker ps --format '{{.Names}}\t{{.Image}}\t{{.Status}}'
docker ps -a --filter name=s14 --format 'ours: {{.Names}} {{.Status}}'
printf 'zombies %s, ours %s\n' "$(ps -eo stat=,user= | awk '$1 ~ /^Z/' | wc -l)" "$(ps -eo stat=,user= | awk '$1 ~ /^Z/ && $2 == "matt"' | wc -l)"
ls -d ~/cerastes*
EOF
  ;;

prep)
  ref=$(full_ref "${2:-}"); C=$(commit_of "$ref")
  mkdir -p "$S/box"
  "${SSH[@]}" "$B" 'mkdir -p ~/cerastes-s14 && rm -f ~/cerastes-s14/*.bundle'
  # a commit that origin/main holds needs no bundle (git refuses an empty one): the lane's clone has it
  rm -f "$S"/box/*.bundle
  if ! git -C "$W" merge-base --is-ancestor "$C" refs/remotes/origin/main; then
    git -C "$W" bundle create -q "$S/box/s14.bundle" '^refs/remotes/origin/main' "$ref"
    "${SCP[@]}" "$S/box/s14.bundle" "$B:cerastes-s14/s14.bundle"
  fi
  # a submodule pin that no remote branch holds goes over in a bundle of its own (none does at S14's session 2)
  for sub in third_party/edg third_party/vlibc third_party/silicon; do
    pin=$(git -C "$W" ls-tree "$C" "$sub" | awk '{print $3}')
    if [[ -z "$(git -C "$W/$sub" branch -r --contains "$pin")" ]]; then
      [[ "$(git -C "$W/$sub" rev-parse HEAD)" == "$pin" ]] || die "$sub: the pin $pin is not pushed and is not the checkout's HEAD"
      git -C "$W/$sub" bundle create -q "$S/box/sub-${sub##*/}.bundle" HEAD --not --remotes
      "${SCP[@]}" "$S/box/sub-${sub##*/}.bundle" "$B:cerastes-s14/sub-${sub##*/}.bundle"
    fi
  done
  box "$ref" "$C" <<'EOF'
set -euo pipefail
ref=$1 C=$2 D=$HOME/cerastes-s14 L=$HOME/cerastes-s14/base
[[ -z "$(docker ps -q --filter name='^s14-check$')" ]] || { echo "s14-check is running: not touching its tree" >&2; exit 1; }
[[ -d $L/.git ]] || git clone -q https://github.com/cerastes-verifier/cerastes "$L"
git -C "$L" fetch -q origin
if [[ -e $D/s14.bundle ]]; then git -C "$L" fetch -q "$D/s14.bundle" "+$ref:refs/heads/s14-check"; fi
git -C "$L" checkout -q --detach "$C"
git -C "$L" submodule sync -q --recursive
git -C "$L" submodule update -q --init --recursive || echo "submodule update failed once (an unpushed pin?)"
for b in "$D"/sub-*.bundle; do
  [[ -e $b ]] || continue
  n=${b##*/sub-}; git -C "$L/third_party/${n%.bundle}" fetch -q "$b" HEAD
done
git -C "$L" submodule update -q --init --recursive
rm -f "$D"/*.bundle
git -C "$L" log -1 --oneline
git -C "$L" submodule status --recursive
[[ "$(git -C "$L" rev-parse HEAD)" == "$C" ]] || { echo "HEAD is not $C" >&2; exit 1; }
[[ -z "$(git -C "$L" status --porcelain)" ]] || { git -C "$L" status --short | head; echo "the lane is not clean" >&2; exit 1; }
! git -C "$L" submodule status --recursive | grep -q '^[-+U]' || { echo "a submodule is not at its pin" >&2; exit 1; }
echo "lane ready at $C"
EOF
  ;;

run)
  ref=$(full_ref "${2:-}"); C=$(commit_of "$ref")
  J=${3:-24}; M=${4:-100g}
  box "$C" "$J" "$M" "$NAME" "$IMAGE" <<'EOF'
set -euo pipefail
C=$1 J=$2 M=$3 NAME=$4 IMAGE=$5 L=$HOME/cerastes-s14/base
[[ "$(git -C "$L" rev-parse HEAD)" == "$C" ]] || { echo "the lane is not at $C: run prep" >&2; exit 1; }
[[ -z "$(git -C "$L" status --porcelain)" ]] || { echo "the lane is not clean" >&2; exit 1; }
[[ -z "$(docker ps -aq --filter name="^$NAME\$")" ]] || { echo "a container $NAME exists already" >&2; exit 1; }
date -u; uptime; free -g; df -h ~; docker ps --format '{{.Names}}\t{{.Status}}'
mkdir -p "$L/build"
rm -f "$L"/build/s14-*
cat > "$L/build/s14-stamp.py" <<'PY'
"""s14-stamp.py: copies stdin to stdout line by line; a stage line of check.sh (`==== name`) gets the time (UTC) at its end."""
import datetime
import sys

def now():
    return datetime.datetime.now(datetime.timezone.utc).strftime('%H:%M:%S')

for line in sys.stdin:
    if line.startswith('==== '):
        line = line.rstrip('\n') + '  [' + now() + ']\n'
    sys.stdout.write(line)
    sys.stdout.flush()
print('END [' + now() + ']')
PY
cat /proc/sys/kernel/random/boot_id > "$L/build/s14-boot-id"
docker run -d --init --memory "$M" --name "$NAME" -v "$L:/work/cerastes" -e CERASTES_CI_PROFILE=ubuntu-26.04 -e CERASTES_JOBS="$J" "$IMAGE" sleep infinity
[[ "$(docker inspect -f '{{.HostConfig.Init}}' "$NAME")" == true ]] || { echo "$NAME has no init" >&2; exit 1; }
# a new lane has no tools: the full bootstrap first (check.sh itself only runs --build-only)
docker exec -d "$NAME" bash -c 'cd /work/cerastes && { date -u +%FT%TZ > build/s14-start; scripts/bootstrap.sh > build/s14-boot.log 2>&1; } && { set -o pipefail; CERASTES_LONG=1 scripts/check.sh 2>&1 | python3 -u build/s14-stamp.py > build/s14-check.log; }; echo $? > build/s14-check.exit; date -u +%FT%TZ >> build/s14-check.exit'
echo "started $NAME at $C with $J jobs, $M"
EOF
  ;;

status)
  box "$NAME" <<'EOF'
set -u
NAME=$1 L=$HOME/cerastes-s14/base
date -u; uptime; free -g | head -2
[[ -d $L ]] || { echo "no lane"; exit 0; }
git -C "$L" log -1 --oneline
printf 'boot id at start %s, now %s\n' "$(cat "$L/build/s14-boot-id" 2>/dev/null)" "$(cat /proc/sys/kernel/random/boot_id)"
docker ps --format '{{.Names}}\t{{.Status}}'
docker stats --no-stream --format '{{.Name}} cpu {{.CPUPerc}} mem {{.MemUsage}}' "$NAME" 2>/dev/null
docker inspect -f 'init {{.HostConfig.Init}} running {{.State.Running}} oom-killed {{.State.OOMKilled}}' "$NAME" 2>/dev/null
cat "$L/build/s14-start" 2>/dev/null
if [[ -e $L/build/s14-check.exit ]]; then echo "EXIT:"; cat "$L/build/s14-check.exit"; else echo "no exit file: still running (or never started)"; fi
log=$L/build/s14-check.log
if [[ -e $log ]]; then
  grep '^==== ' "$log"
  printf 'PASS lines %s, FAIL lines %s\n' "$(grep -c '^PASS' "$log")" "$(grep -c '^FAIL' "$log")"
  grep -A6 '^FAIL' "$log" | head -80
  grep -E 'passed, [0-9]+ failed|check\.sh:|^END ' "$log" | tail -20
  echo '--- tail'; tail -5 "$log"
else
  echo '--- boot log tail'; tail -5 "$L/build/s14-boot.log" 2>/dev/null
fi
EOF
  ;;

fetch)
  mkdir -p "$S/box"
  for f in s14-boot.log s14-check.log s14-check.exit s14-boot-id s14-start; do
    "${SCP[@]}" "$B:cerastes-s14/base/build/$f" "$S/box/$f" || printf 'boxcheck.sh: %s was not copied\n' "$f" >&2
  done
  ls -l "$S/box"
  ;;

clean)
  box "$NAME" <<'EOF'
set -euo pipefail
NAME=$1 D=$HOME/cerastes-s14
if [[ -n "$(docker ps -aq --filter name="^$NAME\$")" ]]; then
  src=$(docker inspect -f '{{range .Mounts}}{{.Source}}{{end}}' "$NAME")
  [[ "$src" == "$D/base" ]] || { echo "$NAME mounts $src, not our lane: not removed" >&2; exit 1; }
  docker rm -f "$NAME"
fi
rm -rf "$D"
docker ps -a --filter name=s14 --format 'left: {{.Names}}'
ls -d ~/cerastes*
printf 'zombies %s, ours %s\n' "$(ps -eo stat=,user= | awk '$1 ~ /^Z/' | wc -l)" "$(ps -eo stat=,user= | awk '$1 ~ /^Z/ && $2 == "matt"' | wc -l)"
df -h ~
EOF
  rm -f "$S"/box/*.bundle
  ;;

*)
  die "usage: boxcheck.sh look|prep|run|status|fetch|clean [ref] [jobs] [memory]"
  ;;
esac
