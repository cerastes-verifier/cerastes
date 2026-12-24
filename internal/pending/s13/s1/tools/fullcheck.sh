#!/usr/bin/env bash
# fullcheck.sh <commit> | status | fetch | clean: S13 session 1's full check of <commit> (CERASTES_LONG=1 scripts/check.sh) on the box, detached, in our own lane
# ~/cerastes-s13 there.  ~/cerastes-m4.7/base is only read (the lane's first clone and the submodules' --reference).
#   <commit>  a hash (never HEAD or a branch name): makes or updates the lane, ships a bundle, starts the container and the check, and looks that it runs.
#             JOBS (24), MEM (100g), BUILD_JOBS (JOBS); ALONGSIDE=1 starts although another check or test run works there.
#   status    the container, the stage, the PASS and FAIL counts, the end if there is one, load and memory.
#   fetch     the logs and a summary to build/s13/s1/full-check/.
#   clean     removes the container, the lane and the local temporary ref; counts zombies.  Run `fetch` first.
set -euo pipefail

W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13
S=$W/build/s13/s1
B=matt@clang4.cpp.al
NAME=cerastes-s13-check
IMAGE=cerastes-e1d:26.04
OUT=$S/full-check
REF=refs/tmp/s13-fullcheck
SSH=(ssh -o ConnectTimeout=20 -o BatchMode=yes "$B")

usage() {
  sed -n '2,8p' "$0" >&2
  exit 2
}

start() {
  local commit have mb bundle
  local jobs=${JOBS:-24} mem=${MEM:-100g} build_jobs=${BUILD_JOBS:-${JOBS:-24}}
  if [[ ! $1 =~ ^[0-9a-f]{7,40}$ ]]; then
    echo "fullcheck.sh: give the commit as a hash, not '$1'" >&2
    exit 2
  fi
  commit=$(git -C "$W" rev-parse --verify "$1^{commit}")
  echo "commit $commit: $(git -C "$W" log -1 --format=%s "$commit" | cut -c1-120)"
  git -C "$W" ls-tree "$commit" third_party/edg third_party/silicon third_party/vlibc | awk '{print "pin " $4 " " $3}'

  # before anything is changed there: who else runs
  "${SSH[@]}" bash -s -- "$NAME" "${ALONGSIDE:-0}" <<'REMOTE'
set -euo pipefail
name=$1 alongside=$2
date -u +%FT%TZ
uptime
free -g
docker ps --format '{{.Names}}  {{.Image}}  {{.Status}}'
if docker inspect "$name" >/dev/null 2>&1; then
  echo "fullcheck.sh: container $name exists already (status, then clean)" >&2
  exit 1
fi
busy=$(ps -eo pid,user,etime,args | grep -E '[s]cripts/(check\.sh|bootstrap\.sh|run_tests\.py|run_selftests\.py)' | cut -c1-160 || true)
if [[ -n $busy ]]; then
  printf '%s\n' "$busy" | head -n 8
  if [[ $alongside != 1 ]]; then
    echo "fullcheck.sh: another session's check or test run is working there (above): wait or ask, or ALONGSIDE=1" >&2
    exit 1
  fi
fi
docker image inspect -f '{{.Id}}' cerastes-e1d:26.04
REMOTE

  # the lane: cloned once from M4.7's (read only there)
  have=$("${SSH[@]}" bash -s <<'REMOTE'
set -euo pipefail
if [[ ! -d ~/cerastes-s13 ]]; then
  git clone -q --no-hardlinks --no-checkout ~/cerastes-m4.7/base ~/cerastes-s13
fi
git -C ~/cerastes-s13 rev-parse HEAD
REMOTE
  )

  # ship what the lane lacks
  if ! "${SSH[@]}" "git -C ~/cerastes-s13 cat-file -e $commit^{commit}" 2>/dev/null; then
    mkdir -p "$OUT"
    bundle=$OUT/s13.bundle
    git -C "$W" update-ref "$REF" "$commit"
    mb=
    if git -C "$W" cat-file -e "$have^{commit}" 2>/dev/null; then
      mb=$(git -C "$W" merge-base "$commit" "$have" || true)
    fi
    if [[ -n $mb ]]; then
      git -C "$W" bundle create -q "$bundle" "$mb..$REF"
    else
      git -C "$W" bundle create -q "$bundle" "$REF"
    fi
    scp -q -o BatchMode=yes "$bundle" "$B:cerastes-s13/s13.bundle"
    "${SSH[@]}" "set -e; git -C ~/cerastes-s13 fetch -q ~/cerastes-s13/s13.bundle $REF:$REF; rm ~/cerastes-s13/s13.bundle"
    git -C "$W" update-ref -d "$REF"
    rm -f "$bundle"
  fi

  "${SSH[@]}" bash -s -- "$commit" "$jobs" "$mem" "$build_jobs" "$NAME" "$IMAGE" <<'REMOTE'
set -euo pipefail
commit=$1 jobs=$2 mem=$3 build_jobs=$4 name=$5 image=$6
ref=$HOME/cerastes-m4.7/base/.git/modules/third_party
cd ~/cerastes-s13
git checkout -q --detach "$commit"
git submodule sync -q --recursive
for m in edg silicon vlibc; do
  git submodule update -q --init --reference "$ref/$m" --dissociate "third_party/$m"
done
git -C third_party/silicon submodule update -q --init --reference "$ref/silicon/modules/silver" --dissociate silver
test "$(git rev-parse HEAD)" = "$commit"
git submodule status --recursive
if git submodule status --recursive | grep -q '^[-+U]'; then
  echo "fullcheck.sh: a submodule is not at its pin" >&2
  exit 1
fi
if [[ -n $(git status --porcelain) ]]; then
  git status --porcelain | head -10
  echo "fullcheck.sh: the lane is not clean" >&2
  exit 1
fi
mkdir -p build
rm -f build/s13-*
# the log with the time of each stage
cat > build/s13-stamp.py <<'STAMP'
import datetime
import sys


def now():
    return datetime.datetime.now(datetime.timezone.utc).strftime("%H:%M:%S")


for line in sys.stdin:
    if line.startswith("==== "):
        line = line.rstrip("\n") + "  [" + now() + "]\n"
    sys.stdout.write(line)
    sys.stdout.flush()
print("END [" + now() + "]")
STAMP
cat > build/s13-run.sh <<'RUN'
#!/usr/bin/env bash
# in the container: the full bootstrap (a fresh lane has no tools), then the check; build/s13-check.exit holds the exit code and the end time
cd /work/cerastes || exit 1
echo "start $(date -u +%FT%TZ) commit $(git rev-parse HEAD)" > build/s13-check.start
rc=0
CERASTES_CLANG_MAJOR=21 CERASTES_GCC_MAJOR=16 nice -n 10 scripts/bootstrap.sh > build/s13-boot.log 2>&1 || rc=$?
if [[ $rc -eq 0 ]]; then
  set -o pipefail
  CERASTES_LONG=1 nice -n 10 scripts/check.sh 2>&1 | python3 -u build/s13-stamp.py > build/s13-check.log || rc=$?
fi
echo "$rc" > build/s13-check.exit
date -u +%FT%TZ >> build/s13-check.exit
RUN
docker run -d --init --memory "$mem" --name "$name" -v "$HOME/cerastes-s13:/work/cerastes" -e CERASTES_CI_PROFILE=ubuntu-26.04 -e CERASTES_JOBS="$jobs" \
  -e CERASTES_BUILD_JOBS="$build_jobs" "$image" sleep infinity >/dev/null
docker exec -d "$name" bash /work/cerastes/build/s13-run.sh
sleep 45
echo "--- after 45 s"
docker inspect -f 'running={{.State.Running}} init={{.HostConfig.Init}} memory={{.HostConfig.Memory}}' "$name"
docker top "$name" -eo pid,etime,args | grep -E 's13-run|bootstrap\.sh|check\.sh' | cut -c1-160 || { echo "fullcheck.sh: nothing of the check runs in $name" >&2; cat build/s13-check.exit 2>/dev/null || true; tail -n 20 build/s13-boot.log || true; exit 1; }
cat build/s13-check.start
tail -n 3 build/s13-boot.log
echo "jobs=$jobs mem=$mem"
REMOTE
}

status() {
  "${SSH[@]}" bash -s -- "$NAME" <<'REMOTE'
name=$1
date -u +%FT%TZ
docker inspect -f 'container: running={{.State.Running}} oomkilled={{.State.OOMKilled}} started={{.State.StartedAt}}' "$name" 2>/dev/null || echo "container: none"
cd ~/cerastes-s13 2>/dev/null || { echo "lane: none"; exit 0; }
cat build/s13-check.start 2>/dev/null
if [[ -f build/s13-check.log ]]; then
  echo "stage: $(grep '^==== ' build/s13-check.log | tail -n 1)"
  echo "tests: $(grep -c '^PASS ' build/s13-check.log) PASS, $(grep -c '^FAIL ' build/s13-check.log) FAIL lines"
  grep '^FAIL ' build/s13-check.log | head -20
  grep -E ' passed, [0-9]+ failed' build/s13-check.log
  tail -n 2 build/s13-check.log | cut -c1-200
elif [[ -f build/s13-boot.log ]]; then
  echo "stage: bootstrap"
  tail -n 3 build/s13-boot.log | cut -c1-200
fi
if [[ -f build/s13-check.exit ]]; then
  echo "END: exit $(tr '\n' ' ' < build/s13-check.exit)"
else
  docker top "$name" -eo pid,args 2>/dev/null | grep -q -E 's13-run' && echo "still running" || echo "no exit file and no s13-run process: look (a reset, or the container stopped)"
fi
uptime
free -g | head -2
docker ps --format '{{.Names}}  {{.Status}}'
REMOTE
}

fetch() {
  mkdir -p "$OUT"
  scp -q -o BatchMode=yes "$B:cerastes-s13/build/s13-check.*" "$B:cerastes-s13/build/s13-boot.log" "$OUT/"
  {
    echo "exit: $(tr '\n' ' ' < "$OUT/s13-check.exit" 2>/dev/null || echo 'not ended')"
    cat "$OUT/s13-check.start" 2>/dev/null || true
    grep -E '^==== |^END |passed, [0-9]+ failed|^lint_viper:|^cerastes-vir-selftest:|^walker_oracle:|^check\.sh:|^check_doc_examples|^EDG tree:|^vlibc tree:' "$OUT/s13-check.log" || true
    echo "FAIL lines: $(grep -c '^FAIL ' "$OUT/s13-check.log" || true)"
    grep -A6 '^FAIL ' "$OUT/s13-check.log" | head -200 || true
  } > "$OUT/summary.txt"
  ls -l "$OUT"
  tail -n 15 "$OUT/summary.txt"
}

clean() {
  "${SSH[@]}" bash -s -- "$NAME" <<'REMOTE'
set -uo pipefail
name=$1
if docker inspect "$name" >/dev/null 2>&1; then
  docker rm -f "$name" >/dev/null && echo "container $name removed"
fi
# the container's user is uid 1009 (matt), so its files are ours to remove
rm -rf ~/cerastes-s13
test ! -e ~/cerastes-s13 && echo "lane ~/cerastes-s13 removed"
docker ps -a --format '{{.Names}}' | grep -c '^cerastes-s13' || true
echo "zombies: $(ps -eo stat= | grep -c '^Z')"
ps -eo stat,ppid,user,etime,args | awk '$1 ~ /^Z/' | cut -c1-160
df -h ~ | tail -n 1
REMOTE
  git -C "$W" update-ref -d "$REF" 2>/dev/null || true
}

[[ $# -eq 1 ]] || usage
case $1 in
  status) status ;;
  fetch) fetch ;;
  clean) clean ;;
  -*) usage ;;
  *) start "$1" ;;
esac
