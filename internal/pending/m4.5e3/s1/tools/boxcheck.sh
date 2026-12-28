#!/usr/bin/env bash
# boxcheck.sh look|prep|run|rest|status|fetch|clean: the JOINT full check of M4.5e3 (session 1) and M4.5e1f on the box, detached, in M4.5e1f's lane
# ~/cerastes-e1f/base and its container e1f-check (docker run --init, 160 GB).  Every step but `look`, `status` and `fetch` changes that lane or
# container and needs E1F_IS_OURS=1: set it only after the orchestrator has said that they are ours.  Our files on the box are build/joint-*; the
# other session's (build/e1f-*) are only copied.  This session's check in a lane of its own is boxcheck-alone.sh (lane ~/cerastes-e3).
#   look                        read only: load, memory, disk, containers, zombies, lanes, the lane's commit
#   prep <branch>               the joined commit (<branch> of W) brought over in a bundle, the lane detached at it, clean, submodules at their pins
#   run  <branch> [jobs] [maxload]
#                               removes the lane's cerastes build (build/cmake, the three binaries, build/vpr*; the tools and EDG's build stay),
#                               then CERASTES_LONG=1 CERASTES_CHECK_KEEP_GOING=1 scripts/check.sh in the container (24 jobs; not above load
#                               <maxload>, 100), whose build stage rebuilds it; returns at once
#   rest [jobs]                 only after a red tests stage: check.sh's later stages on the same build and build/vpr, THEN the failed tests alone
#                               (-j 1; a rerun empties build/vpr, so it comes last); returns at once
#   status                      where things stand (read only)
#   fetch                       copies our logs and exit files, and the other session's, to S/box/
#   clean                       removes the container e1f-check, the lane ~/cerastes-e1f and the local bundle (run fetch first)
# The bundle needs a ref's name; nothing is written to W's git.
set -euo pipefail

W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3
S=$W/build/m4.5e3/s1
B=matt@clang4.cpp.al
SSH=(ssh -o BatchMode=yes -o ConnectTimeout=20 -i /home/matt/.ssh/id_rsa)
SCP=(scp -q -o BatchMode=yes -o ConnectTimeout=20 -i /home/matt/.ssh/id_rsa)

die() { printf 'boxcheck.sh: %s\n' "$*" >&2; exit 1; }
box() { "${SSH[@]}" "$B" bash -s -- "$@"; }
ours() { [[ "${E1F_IS_OURS:-}" == 1 ]] || die "the lane and the container are M4.5e1f's: set E1F_IS_OURS=1 once the orchestrator has said they are ours"; }

full_ref() { [[ -n "${1:-}" ]] || die "name the branch that holds the joined commit"; git -C "$W" rev-parse --verify --symbolic-full-name "$1"; }
commit_of() { git -C "$W" rev-parse --verify "$1^{commit}"; }

# What every step that changes the lane or starts work needs, on the box: the container is e1f-check over that lane, with an init and 160 GB, and does
# nothing but sleep (positive identification: every process in it is docker's init or `sleep infinity`)
# shellcheck disable=SC2016
IDLE='
ours_and_idle() {
  local src others
  src=$(docker inspect -f "{{range .Mounts}}{{.Source}}{{end}}" e1f-check)
  [[ "$src" == "$HOME/cerastes-e1f/base" ]] || { echo "e1f-check mounts $src, not the lane" >&2; return 1; }
  [[ "$(docker inspect -f "{{.State.Running}} {{.HostConfig.Init}} {{.HostConfig.Memory}}" e1f-check)" == "true true 171798691840" ]] || { echo "e1f-check is not running with an init and 160 GB" >&2; return 1; }
  others=$(docker top e1f-check -eo pid,args | tail -n +2 | grep -Ev "^ *[0-9]+ +(/sbin/docker-init -- sleep infinity|sleep infinity)\$" || true)
  [[ -z "$others" ]] || { echo "e1f-check is busy:" >&2; head -10 <<<"$others" >&2; return 1; }
}
'

# The bundle of $1 (a full ref) at commit $2, copied beside the lane; none when origin/main already holds the commit.
send_bundle() {
  local ref=$1 C=$2 sub pin
  mkdir -p "$S/box"
  # a submodule pin that no remote branch holds would need a bundle of its own: not done here, stop
  for sub in third_party/edg third_party/vlibc third_party/silicon; do
    pin=$(git -C "$W" ls-tree "$C" "$sub" | awk '{print $3}')
    [[ -n "$(git -C "$W/$sub" branch -r --contains "$pin")" ]] || die "$sub: the pin $pin is on no remote branch"
  done
  "${SSH[@]}" "$B" 'test -d ~/cerastes-e1f/base/.git && rm -f ~/cerastes-e1f/joint.bundle'
  rm -f "$S/box/joint.bundle"
  if ! git -C "$W" merge-base --is-ancestor "$C" refs/remotes/origin/main; then
    git -C "$W" bundle create -q "$S/box/joint.bundle" '^refs/remotes/origin/main' "$ref"
    "${SCP[@]}" "$S/box/joint.bundle" "$B:cerastes-e1f/joint.bundle"
  fi
}

cmd=${1:-}
case $cmd in
look)
  box <<'EOF'
set -u
date -u; cat /proc/sys/kernel/random/boot_id; uptime; nproc; free -g; df -h ~
docker ps --format '{{.Names}}\t{{.Image}}\t{{.Status}}'
docker inspect -f 'e1f-check: init {{.HostConfig.Init}} memory {{.HostConfig.Memory}} running {{.State.Running}} mounts {{range .Mounts}}{{.Source}}{{end}}' e1f-check 2>/dev/null || echo 'no container e1f-check'
docker top e1f-check -eo pid,etime,args 2>/dev/null | head -12
git -C ~/cerastes-e1f/base log -1 --oneline 2>/dev/null; git -C ~/cerastes-e1f/base status --porcelain 2>/dev/null | head -5
printf 'zombies %s, of user matt %s\n' "$(ps -eo stat=,user= | awk '$1 ~ /^Z/' | wc -l)" "$(ps -eo stat=,user= | awk '$1 ~ /^Z/ && $2 == "matt"' | wc -l)"
ls -d ~/cerastes*
EOF
  ;;

prep)
  ours
  ref=$(full_ref "${2:-}"); C=$(commit_of "$ref")
  send_bundle "$ref" "$C"
  box "$ref" "$C" <<EOF
set -euo pipefail
$IDLE
ref=\$1 C=\$2 D=\$HOME/cerastes-e1f L=\$HOME/cerastes-e1f/base
ours_and_idle
[[ -z "\$(git -C "\$L" status --porcelain)" ]] || { git -C "\$L" status --short | head; echo "the lane is not clean: not moved" >&2; exit 1; }
echo "the lane was at \$(git -C "\$L" log -1 --oneline)"
git -C "\$L" fetch -q origin
if [[ -e \$D/joint.bundle ]]; then git -C "\$L" fetch -q "\$D/joint.bundle" "+\$ref:refs/heads/joint-check"; fi
git -C "\$L" checkout -q --detach "\$C"
git -C "\$L" submodule sync -q --recursive
git -C "\$L" submodule update -q --init --recursive
rm -f "\$D/joint.bundle"
git -C "\$L" log -1 --oneline
git -C "\$L" submodule status --recursive
[[ "\$(git -C "\$L" rev-parse HEAD)" == "\$C" ]] || { echo "HEAD is not \$C" >&2; exit 1; }
[[ -z "\$(git -C "\$L" status --porcelain)" ]] || { git -C "\$L" status --short | head; echo "the lane is not clean" >&2; exit 1; }
if git -C "\$L" submodule status --recursive | grep -q "^[-+U]"; then echo "a submodule is not at its pin" >&2; exit 1; fi
echo "lane ready at \$C"
EOF
  ;;

run)
  ours
  ref=$(full_ref "${2:-}"); C=$(commit_of "$ref")
  J=${3:-24}; MAXLOAD=${4:-100}
  box "$C" "$J" "$MAXLOAD" <<EOF
set -euo pipefail
$IDLE
C=\$1 J=\$2 MAXLOAD=\$3 L=\$HOME/cerastes-e1f/base
[[ "\$(git -C "\$L" rev-parse HEAD)" == "\$C" ]] || { echo "the lane is not at \$C: run prep" >&2; exit 1; }
[[ -z "\$(git -C "\$L" status --porcelain)" ]] || { echo "the lane is not clean" >&2; exit 1; }
if git -C "\$L" submodule status --recursive | grep -q "^[-+U]"; then echo "a submodule is not at its pin: run prep" >&2; exit 1; fi
[[ -s \$L/build/toolchain.env && -s \$L/build/env.sh ]] || { echo "the lane has no bootstrap" >&2; exit 1; }
[[ ! -e \$L/build/joint-check.log ]] || { echo "the joint check ran already (build/joint-check.log): fetch it and move it away first" >&2; exit 1; }
ours_and_idle
date -u; uptime; free -g; df -h ~; docker ps --format '{{.Names}}\t{{.Status}}'
load=\$(cut -d. -f1 /proc/loadavg)
(( load <= MAXLOAD )) || { echo "load \$load is above \$MAXLOAD: not started" >&2; exit 1; }
if (( J > 24 )); then echo "more than 24 jobs with the long tier: not started" >&2; exit 1; fi
# a clean build of cerastes: the other session's binaries and trees go, the tools, Silicon and EDG's build stay
docker exec e1f-check sh -c 'cd /work/cerastes && rm -rf build/cmake build/cerastes build/cerastes-fe build/cerastes-vir-selftest build/vpr build/vpr-regen'
cat > "\$L/build/joint-stamp.py" <<'PY'
"""joint-stamp.py: copies stdin to stdout line by line; a stage line of check.sh (\`==== name\`) gets the time (UTC) at its end."""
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
cat /proc/sys/kernel/random/boot_id > "\$L/build/joint-boot-id"
docker exec -d -e CERASTES_CHECK_KEEP_GOING=1 -e CERASTES_JOBS="\$J" -e CERASTES_BUILD_JOBS="\$J" e1f-check bash -c 'cd /work/cerastes && { date -u +%FT%TZ > build/joint-start; set -o pipefail; CERASTES_LONG=1 scripts/check.sh 2>&1 | python3 -u build/joint-stamp.py > build/joint-check.log; }; echo \$? > build/joint-check.exit; date -u +%FT%TZ >> build/joint-check.exit'
echo "started the joint check at \$C with \$J jobs"
EOF
  ;;

rest)
  ours
  J=${2:-24}
  box "$J" <<EOF
set -euo pipefail
$IDLE
J=\$1 L=\$HOME/cerastes-e1f/base
log=\$L/build/joint-check.log
[[ -s \$L/build/joint-check.exit ]] || { echo "the check has not ended" >&2; exit 1; }
[[ "\$(head -1 "\$L/build/joint-check.exit")" != 0 ]] || { echo "the check is green: nothing to do" >&2; exit 1; }
grep -q '^==== tests' "\$log" && ! grep -q '^==== viper lint' "\$log" || { echo "the check did not stop at the tests stage: nothing started" >&2; exit 1; }
[[ ! -e \$L/build/joint-rest.log ]] || { echo "rest ran already" >&2; exit 1; }
ours_and_idle
date -u; uptime; printf 'FAIL lines of the check: %s\n' "\$(grep -c '^FAIL' "\$log")"
python3 - "\$L/scripts/check.sh" "\$L/build/joint-rest-stages.sh" <<'PY'
import sys
t = open(sys.argv[1]).read()


def once(old, new):
    global t
    assert t.count(old) == 1, old
    t = t.replace(old, new)


once('if python3 scripts/run_tests.py --pr-base="\$pr_base" \${long_flag:+"\$long_flag"} \${keep_going_flag:+"\$keep_going_flag"}; then\\n', 'if echo "not run here: see build/joint-check.log"; then\\n')
once('if runs "harness self-test"; then', 'if false; then')
once("printf '\\\\ncheck.sh: all green\\\\n'", "printf '\\\\ncheck.sh, the stages after the tests (with the trees, build, lint and configuration): green; tests and harness self-test: build/joint-check.log\\\\n'")
open(sys.argv[2], 'w').write(t)
PY
chmod +x "\$L/build/joint-rest-stages.sh"
# the failed tests alone come LAST; an empty list runs nothing (run_tests.py with no path would run everything)
cat > "\$L/build/joint-rest.sh" <<'REST'
#!/usr/bin/env bash
set -uo pipefail
cd /work/cerastes
echo "\$(date -u +%FT%TZ) the later stages start"
CERASTES_LONG=1 build/joint-rest-stages.sh 2>&1 | python3 -u build/joint-stamp.py > build/joint-rest-stages.log
rc=\$?
echo "\$rc" > build/joint-rest-stages.exit
echo "\$(date -u +%FT%TZ) the later stages ended with exit \$rc"
files=()
while IFS= read -r f; do
  if [[ -f "\$f" && ( "\$f" == tests/* || "\$f" == doc/* ) ]]; then files+=("\$f"); else echo "not a test file, not rerun: \$f"; fi
done < <(grep '^FAIL' build/joint-check.log | awk '{print \$2}' | sort -u)
if (( \${#files[@]} == 0 )); then
  echo "no failed test file: nothing rerun"
else
  python3 scripts/run_tests.py -v -j 1 "\${files[@]}" > build/joint-solo.log 2>&1
  rc=\$?
  echo "\$rc" > build/joint-solo.exit
  echo "\$(date -u +%FT%TZ) alone, \${files[*]}: exit \$rc: \$(tail -1 build/joint-solo.log)"
fi
echo DONE
REST
chmod +x "\$L/build/joint-rest.sh"
docker exec -d -e CERASTES_JOBS="\$J" e1f-check bash -c 'cd /work/cerastes && build/joint-rest.sh > build/joint-rest.log 2>&1'
echo "started the later stages with \$J jobs"
EOF
  ;;

status)
  box <<'EOF'
set -u
L=$HOME/cerastes-e1f/base
date -u; uptime; free -g | head -2
[[ -d $L ]] || { echo "no lane"; exit 0; }
git -C "$L" log -1 --oneline
printf 'boot id at start %s, now %s\n' "$(cat "$L/build/joint-boot-id" 2>/dev/null)" "$(cat /proc/sys/kernel/random/boot_id)"
docker ps --format '{{.Names}}\t{{.Status}}'
if [[ -n "$(docker ps -aq --filter name='^e1f-check$')" ]]; then
  docker stats --no-stream --format '{{.Name}} cpu {{.CPUPerc}} mem {{.MemUsage}} pids {{.PIDs}}' e1f-check
  docker inspect -f 'init {{.HostConfig.Init}} running {{.State.Running}} oom-killed {{.State.OOMKilled}}' e1f-check
  # the cgroup's own count of kills for memory: a child killed inside the container does not set docker's flag
  docker exec e1f-check sh -c 'grep -E "^oom" /sys/fs/cgroup/memory.events; printf "memory peak "; cat /sys/fs/cgroup/memory.peak' | tr '\n' ' '; echo
else
  echo "no container e1f-check"
fi
for k in check rest-stages solo; do
  [[ -e $L/build/joint-$k.exit ]] && printf '%s: exit and end %s\n' "$k" "$(tr '\n' ' ' < "$L/build/joint-$k.exit")"
done
[[ -e $L/build/joint-start ]] && printf 'check started %s\n' "$(cat "$L/build/joint-start")"
log=$L/build/joint-check.log
if [[ -e $log ]]; then
  grep '^==== ' "$log"
  printf 'PASS lines %s, FAIL lines %s\n' "$(grep -c '^PASS' "$log")" "$(grep -c '^FAIL' "$log")"
  # every FAIL block: the FAIL line and the indented lines after it
  awk '/^FAIL/ { on = 1; print; next } on && /^      / { print; next } { on = 0 }' "$log"
  grep -E 'passed, [0-9]+ failed|check\.sh:|^END ' "$log" | tail -20
  echo '--- tail'; tail -5 "$log"
fi
if [[ -e $L/build/joint-rest.log ]]; then
  echo '--- rest'; cat "$L/build/joint-rest.log"; grep -E '^==== |check\.sh|passed, [0-9]+ failed' "$L/build/joint-rest-stages.log" 2>/dev/null | tail -20
fi
EOF
  ;;

fetch)
  mkdir -p "$S/box"
  for f in check.log check.exit boot-id start rest.log rest-stages.log rest-stages.exit solo.log solo.exit; do
    "${SCP[@]}" "$B:cerastes-e1f/base/build/joint-$f" "$S/box/joint-$f" || printf 'boxcheck.sh: joint-%s was not copied\n' "$f" >&2
  done
  # the other session's files, so that `clean` loses nothing of theirs
  "${SCP[@]}" "$B:cerastes-e1f/base/build/e1f-*" "$S/box/" || printf 'boxcheck.sh: no e1f-* file was copied\n' >&2
  ls -l "$S/box"
  ;;

clean)
  ours
  box <<'EOF'
set -euo pipefail
D=$HOME/cerastes-e1f
if [[ -n "$(docker ps -aq --filter name='^e1f-check$')" ]]; then
  src=$(docker inspect -f '{{range .Mounts}}{{.Source}}{{end}}' e1f-check)
  [[ "$src" == "$D/base" ]] || { echo "e1f-check mounts $src, not the lane: not removed" >&2; exit 1; }
  docker rm -f e1f-check
fi
rm -rf "$D"
docker ps -a --filter name='^e1f-check$' --format 'left: {{.Names}}'
ls -d ~/cerastes*
printf 'zombies %s, of user matt %s\n' "$(ps -eo stat=,user= | awk '$1 ~ /^Z/' | wc -l)" "$(ps -eo stat=,user= | awk '$1 ~ /^Z/ && $2 == "matt"' | wc -l)"
df -h ~
EOF
  rm -f "$S"/box/*.bundle
  ;;

*)
  die "usage: boxcheck.sh look|prep|run|rest|status|fetch|clean"
  ;;
esac
