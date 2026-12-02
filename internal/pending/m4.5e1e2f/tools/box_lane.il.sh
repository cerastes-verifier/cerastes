#!/usr/bin/env bash
# Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
#
# The x86-64 box's lanes (internal/handoff.md section 6, "The box from M4.5e1d on"): a lane is a copy of
# a cerastes checkout under ~/<CERASTES_BOX_DIR>/<lane> on the box, with a container of its own whose
# /work/cerastes is that directory.  This script is the commands M4.5e1d typed by hand.
#
# Usage: scripts/box_lane.sh [--dry-run] <subcommand> ...
#   snap <name> [<base>] [-- <path>...]
#                          commit the working tree as a commit object (a temporary index, no branch moves,
#                          the working tree and the real index untouched), parent <base> (default HEAD),
#                          into refs/tmp/<name>; prints the ref.  With paths: only those paths differ from
#                          <base> (use it when other agents have uncommitted work in the same worktree)
#   setup <lane>           make the lane (a cp -a of the seed lane, CERASTES_BOX_SEED) if it is missing,
#                          and a container <CERASTES_BOX_PREFIX><lane> from the image (docker run --init)
#   ship <lane> <ref>      bundle <ref> (a branch or a ref such as refs/tmp/<name>), copy the bundle to the
#                          box, fetch it into the lane and check it out DETACHED with -f: the lane is a
#                          mirror, its uncommitted work is discarded
#   build <lane> [--fast]  scripts/bootstrap.sh --build-only in the lane's container (--fast: only ninja
#                          -C build/cmake, for an edit under src/ that changes no pin or option)
#   run <lane> <command>   <command> in the lane's container, in /work/cerastes, after . build/env.sh;
#                          refused when the command line carries a job count (-j N, --jobs N, CERASTES_JOBS=N)
#                          above the lane's count
#   quota [capped|window]  show the lanes' job counts and the table in force; with an argument switch the six
#                          lanes to the capped table or to the window's by rewriting the CERASTES_BOX_QUOTA line
#                          of the box.env that CERASTES_BOX_ENV names.  `quota capped` is refused when the capped
#                          counts of the lanes in CERASTES_BOX_SUM_LANES add up to more than CERASTES_BOX_CAP;
#                          `quota window` is refused outside 21:00-05:00 UTC.  Needs no box and no network.
#   --self-test            exercise every subcommand with --dry-run against the expected command lines and
#                          check them; needs no box and no network
#
# Job counts (the box rule of the M4.5e1e2f plan, section 4).  With CERASTES_BOX_QUOTA set (capped or window),
# a lane's count is CERASTES_BOX_JOBS_<LANE> (capped) or CERASTES_BOX_WINDOW_JOBS_<LANE> (window), <LANE> in upper
# case; a lane with no count is an error.  Every lane command is run with that count as CERASTES_JOBS (the
# containers were made with 32 baked in) and as CERASTES_BUILD_JOBS (bootstrap.sh's ninja -j), and the `ninja` of
# `build --fast` is given -j with it.  Under `capped` the counts of CERASTES_BOX_SUM_LANES (default "il edg work
# lint audit") must add up to at most CERASTES_BOX_CAP (default 24) at every command, and under `window` a command
# outside 21:00-05:00 UTC is refused (the clock: `date -u`; CERASTES_BOX_HOUR_UTC overrides it in the self-test).
# With CERASTES_BOX_QUOTA unset every lane runs CERASTES_BOX_JOBS (default 32), as before.
#
# Each leg prints its wall time on stderr (box_lane: <leg> <n>s).  --dry-run prints the commands, one per
# line after "+ ", and runs nothing.
#
# Environment.  Required, no default (every subcommand but --self-test and --help refuses to run without
# them, so a session never builds in another session's lanes by forgetting its box.env):
# CERASTES_BOX_DIR (the lanes' directory under the box's home) and CERASTES_BOX_PREFIX (the container name
# prefix, ending in "-").  Optional (defaults): CERASTES_BOX (matt@clang4.cpp.al), CERASTES_BOX_KEY
# (~/.ssh/id_rsa), CERASTES_BOX_IMAGE (cerastes-e1d:26.04), CERASTES_BOX_SEED (the box path that `setup`
# copies; default ~/<CERASTES_BOX_DIR>/work), CERASTES_BOX_JOBS (32; used only without CERASTES_BOX_QUOTA).

set -euo pipefail

box="${CERASTES_BOX:-matt@clang4.cpp.al}"
key="${CERASTES_BOX_KEY:-$HOME/.ssh/id_rsa}"
dir="${CERASTES_BOX_DIR:-}"
prefix="${CERASTES_BOX_PREFIX:-}"
image="${CERASTES_BOX_IMAGE:-cerastes-e1d:26.04}"
seed=""
jobs="${CERASTES_BOX_JOBS:-32}"
dry=0
quota="${CERASTES_BOX_QUOTA:-}"

die() {
  echo "box_lane.sh: $*" >&2
  exit 2
}

# The two variables that name a session's lanes have no default: a missing one is an error, not another
# session's lanes.
require_lane_env() {
  [[ -n "$dir" ]] || die "CERASTES_BOX_DIR is not set (source the session's box.env first)"
  [[ -n "$prefix" ]] || die "CERASTES_BOX_PREFIX is not set (source the session's box.env first)"
  seed="${CERASTES_BOX_SEED:-\$HOME/$dir/work}"
}

# Is the hour (UTC, 00-23) inside the window, 21:00 to 05:00?
in_window() {
  local h="${CERASTES_BOX_HOUR_UTC:-$(date -u +%H)}"
  h=$((10#$h))
  [[ "$h" -ge 21 || "$h" -lt 5 ]]
}

# The capped table's variable of a lane, and the window's.
jobs_var() {
  local up
  up="$(printf '%s' "$2" | tr '[:lower:]' '[:upper:]')"
  case "$1" in
    capped) printf 'CERASTES_BOX_JOBS_%s' "$up" ;;
    window) printf 'CERASTES_BOX_WINDOW_JOBS_%s' "$up" ;;
    *) die "CERASTES_BOX_QUOTA is '$1', not capped or window" ;;
  esac
}

# The capped table's total over the lanes that count towards the cap.
capped_sum() {
  local lane var n sum=0
  for lane in ${CERASTES_BOX_SUM_LANES:-il edg work lint audit}; do
    var="$(jobs_var capped "$lane")" || exit $?
    n="${!var:-}"
    [[ "$n" =~ ^[1-9][0-9]*$ ]] || die "$var is not a job count (the capped table must list every lane that counts)"
    sum=$((sum + n))
  done
  printf '%s' "$sum"
}

# The job count of a lane under the table in force; refuses a table the rule forbids.
lane_jobs() {
  local lane="$1" var n cap sum
  if [[ -z "$quota" ]]; then
    printf '%s' "$jobs"
    return
  fi
  var="$(jobs_var "$quota" "$lane")" || exit $?
  n="${!var:-}"
  [[ "$n" =~ ^[1-9][0-9]*$ ]] || die "$var is not set to a job count (quota $quota)"
  if [[ "$quota" == capped ]]; then
    cap="${CERASTES_BOX_CAP:-24}"
    sum="$(capped_sum)" || exit $?
    [[ "$sum" -le "$cap" ]] || die "the capped table adds up to $sum jobs, over the cap of $cap (box.env)"
  elif ! in_window; then
    die "quota window, but it is $(date -u +%H:%M) UTC, outside 21:00-05:00 (run: scripts/box_lane.sh quota capped)"
  fi
  printf '%s' "$n"
}

usage() {
  sed -n '5,/^[^#]/p' "$0" | sed '$d' | sed 's/^# \{0,1\}//'
}

# Run (or, with --dry-run, print) a local command.
local_cmd() {
  if [[ "$dry" == 1 ]]; then
    printf '+'
    printf ' %q' "$@"
    printf '\n'
  else
    "$@"
  fi
}

# Run a command line on the box: one string the box's shell parses.
box_cmd() {
  local line="$1"
  if [[ "$dry" == 1 ]]; then
    printf '+ ssh %s: %s\n' "$box" "$line"
  else
    ssh -i "$key" -o BatchMode=yes "$box" "$line"
  fi
}

# Run a command line in the lane's container: docker exec on the box, with the lane's job count.
lane_cmd() {
  local lane="$1" line="$2" n
  n="$(lane_jobs "$lane")"
  box_cmd "docker exec -e CERASTES_JOBS=$n -e CERASTES_BUILD_JOBS=$n ${prefix}${lane} bash -c $(printf '%q' "cd /work/cerastes && $line")"
}

check_lane() {
  [[ "$1" =~ ^[a-z0-9]+$ ]] || die "lane name must be lower-case letters and digits: '$1'"
}

# Print a leg's wall time on stderr.
timed() {
  local leg="$1" start
  shift
  start="$(date +%s)"
  "$@"
  echo "box_lane: $leg $(($(date +%s) - start))s" >&2
}

cmd_snap() {
  local name="$1" base=HEAD idx tree commit
  local -a paths=()
  shift
  if [[ $# -gt 0 && "$1" != -- ]]; then
    base="$1"
    shift
  fi
  if [[ $# -gt 0 ]]; then
    [[ "$1" == -- ]] || die "snap <name> [<base>] [-- <path>...]"
    shift
    paths=("$@")
    [[ ${#paths[@]} -gt 0 ]] || die "snap: -- needs at least one path"
  fi
  [[ "$name" =~ ^[A-Za-z0-9._-]+$ ]] || die "snap name: letters, digits, . _ - only: '$name'"
  if [[ "$dry" == 1 ]]; then
    printf '+ GIT_INDEX_FILE=<tmp> git read-tree %s; git add -A%s; git write-tree; git commit-tree -p %s; git update-ref refs/tmp/%s\n' \
      "$base" "${paths[*]:+ -- ${paths[*]}}" "$base" "$name"
    return
  fi
  idx="$(mktemp -u "${TMPDIR:-/tmp}/box_lane_index.XXXXXX")"
  tree="$(GIT_INDEX_FILE="$idx" bash -c 'git read-tree "$1" && shift && git add -A -- "${@:-.}" && git write-tree' _ "$base" ${paths[@]+"${paths[@]}"})"
  rm -f "$idx"
  commit="$(git commit-tree "$tree" -p "$base" -m "snapshot $name (not a session commit)")"
  git update-ref "refs/tmp/$name" "$commit"
  echo "refs/tmp/$name"
}

cmd_setup() {
  local lane="$1" n
  check_lane "$lane"
  n="$(lane_jobs "$lane")"
  box_cmd "mkdir -p \$HOME/$dir && (test -d \$HOME/$dir/$lane || cp -a $seed \$HOME/$dir/$lane)"
  box_cmd "docker inspect ${prefix}${lane} >/dev/null 2>&1 || docker run -d --init --name ${prefix}${lane} -v \$HOME/$dir/$lane:/work/cerastes -e CERASTES_CI_PROFILE=ubuntu-26.04 -e CERASTES_JOBS=$n $image sleep infinity"
}

cmd_ship() {
  local lane="$1" ref="$2" full name bundle
  check_lane "$lane"
  if [[ "$dry" == 1 ]]; then
    full="$ref"
  else
    full="$(git rev-parse --symbolic-full-name "$ref")"
    [[ -n "$full" ]] || die "$ref is not a branch or a ref (a bundle needs a ref name; use 'snap')"
  fi
  name="${full##*/}"
  bundle="${TMPDIR:-/tmp}/box_lane_${name}.bundle"
  timed bundle local_cmd git bundle create "$bundle" "$full"
  timed copy local_cmd scp -q -i "$key" "$bundle" "$box:$dir.$name.bundle"
  timed fetch box_cmd "git -C \$HOME/$dir/$lane fetch -q \$HOME/$dir.$name.bundle $full:refs/remotes/bundle/$name && git -C \$HOME/$dir/$lane checkout -q -f --detach refs/remotes/bundle/$name && git -C \$HOME/$dir/$lane log --oneline -1"
  if [[ "$dry" != 1 ]]; then
    rm -f "$bundle"
  fi
}

cmd_build() {
  local lane="$1" fast="${2:-}" n
  check_lane "$lane"
  n="$(lane_jobs "$lane")"
  if [[ "$fast" == --fast ]]; then
    timed build lane_cmd "$lane" ". build/env.sh && ninja -j$n -C build/cmake"
  elif [[ -z "$fast" ]]; then
    timed build lane_cmd "$lane" "scripts/bootstrap.sh --build-only"
  else
    die "build: unknown option $fast"
  fi
}

# Refuse a command line whose job count is above the lane's: -j N, -jN, --jobs N, --jobs=N, CERASTES_JOBS=N and
# CERASTES_BUILD_JOBS=N, or a -j with no number after it (make's and ninja's "as many as you like").
check_job_words() {
  local n="$1" all="$2" rest flag v num
  rest="$all"
  while [[ "$rest" =~ (^|[^[:alnum:]_-])(-j|--jobs)[[:space:]=]*([^[:space:]]*)(.*)$ ]]; do
    flag="${BASH_REMATCH[2]}"
    v="${BASH_REMATCH[3]}"
    rest="${BASH_REMATCH[4]}"
    if [[ "$v" =~ ^([0-9]+)[^0-9A-Za-z_]*$ ]]; then
      num="${BASH_REMATCH[1]}"
      if [[ "$num" -ge 1 && "$num" -le "$n" ]]; then
        continue
      fi
    fi
    die "run: '$flag $v' is not within the lane's job count of $n (the box rule)"
  done
  rest="$all"
  while [[ "$rest" =~ (CERASTES_(BUILD_)?JOBS)=([^[:space:]]*)(.*)$ ]]; do
    flag="${BASH_REMATCH[1]}"
    v="${BASH_REMATCH[3]}"
    rest="${BASH_REMATCH[4]}"
    if [[ "$v" =~ ^([0-9]+)[^0-9A-Za-z_]*$ ]]; then
      num="${BASH_REMATCH[1]}"
      if [[ "$num" -ge 1 && "$num" -le "$n" ]]; then
        continue
      fi
    fi
    die "run: '$flag=$v' is not within the lane's job count of $n (the box rule)"
  done
}

cmd_run() {
  local lane="$1" line n
  shift
  check_lane "$lane"
  [[ $# -gt 0 ]] || die "run: a command is required"
  n="$(lane_jobs "$lane")"
  check_job_words "$n" "$*"
  line=". build/env.sh && $(printf '%q ' "$@")"
  timed run lane_cmd "$lane" "$line"
}

# The six lanes' counts under the table in force, and with an argument a switch of the table.
cmd_quota() {
  local want="${1:-}" lane var n file tmp
  local lanes="${CERASTES_BOX_ALL_LANES:-base il edg work lint audit}"
  case "$want" in
    "") ;;
    capped)
      quota=capped
      n="$(capped_sum)"
      [[ "$n" -le "${CERASTES_BOX_CAP:-24}" ]] || die "the capped table adds up to $n jobs, over the cap of ${CERASTES_BOX_CAP:-24}"
      ;;
    window)
      in_window || die "it is $(date -u +%H:%M) UTC: the window is 21:00-05:00, not now"
      quota=window
      ;;
    *) die "quota [capped|window]" ;;
  esac
  if [[ -n "$want" ]]; then
    file="${CERASTES_BOX_ENV:-}"
    [[ -n "$file" && -f "$file" ]] || die "CERASTES_BOX_ENV does not name the session's box.env (source it first)"
    grep -q '^export CERASTES_BOX_QUOTA=' "$file" || die "$file has no 'export CERASTES_BOX_QUOTA=' line"
    if [[ "$dry" == 1 ]]; then
      printf '+ sed -i %s: export CERASTES_BOX_QUOTA=%s\n' "$file" "$want"
    else
      tmp="$file.tmp.$$"
      sed "s/^export CERASTES_BOX_QUOTA=.*/export CERASTES_BOX_QUOTA=$want/" "$file" > "$tmp"
      mv "$tmp" "$file"
      printf '%s quota %s\n' "$(date -u '+%Y-%m-%d %H:%M:%S UTC')" "$want" >> "$(dirname "$file")/box-quota.log"
    fi
  fi
  printf 'quota: %s (%s UTC)\n' "${quota:-none: every lane runs ${jobs} jobs}" "$(date -u +%H:%M)"
  if [[ -n "$quota" ]]; then
    for lane in $lanes; do
      var="$(jobs_var "$quota" "$lane")" || exit $?
      printf '  %-6s %s\n' "$lane" "${!var:-unset}"
    done
  fi
}

# The box rule's part of the self-test: per-lane job counts, the cap, the window, `quota`, and the refusal of a
# larger -j.  Each case runs the script under a box.env of its own in a temporary directory.
# shellcheck disable=SC2016
# (the inner scripts and the probe words hold $1 and $(nproc), which must not expand here)
quota_self_test() {
  local self out rc=0 fail=0 tmpdir envfile a
  self="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)/$(basename "${BASH_SOURCE[0]}")"
  tmpdir="$(mktemp -d "${TMPDIR:-/tmp}/box_lane_quota.XXXXXX")"
  envfile="$tmpdir/box.env"
  cat > "$envfile" << EOF
export CERASTES_BOX_ENV=$envfile
export CERASTES_BOX_QUOTA=capped
export CERASTES_BOX_JOBS_BASE=4 CERASTES_BOX_JOBS_IL=4 CERASTES_BOX_JOBS_EDG=4 CERASTES_BOX_JOBS_WORK=6
export CERASTES_BOX_JOBS_LINT=6 CERASTES_BOX_JOBS_AUDIT=4
export CERASTES_BOX_WINDOW_JOBS_BASE=32 CERASTES_BOX_WINDOW_JOBS_IL=32 CERASTES_BOX_WINDOW_JOBS_EDG=32
export CERASTES_BOX_WINDOW_JOBS_WORK=32 CERASTES_BOX_WINDOW_JOBS_LINT=32 CERASTES_BOX_WINDOW_JOBS_AUDIT=32
EOF
  # boxrun [VAR=value ...] <arguments...>: the script (--dry-run) after box.env was sourced and the variables
  # exported; stdout and stderr together in $out, the exit status in $rc
  boxrun() {
    local -a vars=()
    while [[ $# -gt 0 && "$1" =~ ^[A-Z_]+= ]]; do
      vars+=("$1")
      shift
    done
    rc=0
    out="$(env -i PATH="$PATH" HOME="$HOME" CERASTES_BOX=b@h CERASTES_BOX_KEY=/k CERASTES_BOX_DIR=d \
      CERASTES_BOX_PREFIX=p- CERASTES_BOX_IMAGE=img \
      bash -c '. "$1"; shift; while [ "$1" != -- ]; do export "$1"; shift; done; shift; exec bash "$@"' \
      _ "$envfile" ${vars[@]+"${vars[@]}"} -- "$self" --dry-run "$@" 2>&1)" || rc=$?
  }
  expect() {
    local label="$1" want_rc="$2" want_text="$3"
    if [[ "$rc" != "$want_rc" || "$out" != *"$want_text"* ]]; then
      printf 'box_lane.sh --self-test: %s: want exit %s and "%s"\n--- got (exit %s)\n%s\n' "$label" "$want_rc" "$want_text" "$rc" "$out" >&2
      fail=1
    fi
  }
  boxrun run il true
  expect "capped il" 0 "docker exec -e CERASTES_JOBS=4 -e CERASTES_BUILD_JOBS=4 p-il "
  boxrun run work true
  expect "capped work" 0 "docker exec -e CERASTES_JOBS=6 -e CERASTES_BUILD_JOBS=6 p-work "
  boxrun build edg --fast
  expect "capped build --fast" 0 'ninja\ -j4\ -C'
  boxrun setup lint
  expect "capped setup" 0 "-e CERASTES_JOBS=6 img sleep infinity"
  # a count above the lane's, in any spelling
  for a in "-j 7" "-j7" "--jobs=7" "--jobs 7" "CERASTES_JOBS=7" "CERASTES_BUILD_JOBS=99" "-j" "-j0" "(-j 7)" '-j $(nproc)'; do
    boxrun run work bash -c "x $a y"
    expect "run work '$a'" 2 "box rule"
  done
  for a in "-j 6" "-j1" "--jobs=6" "CERASTES_JOBS=6" "(-j 6)" "-j 6;"; do
    boxrun run work bash -c "x $a y"
    expect "run work '$a'" 0 "docker exec"
  done
  boxrun run il python3 scripts/run_tests.py -j 4 --long tests/
  expect "run il -j 4" 0 "docker exec"
  boxrun run il python3 scripts/run_tests.py -j 5 tests/
  expect "run il -j 5" 2 "'-j 5' is not within the lane's job count of 4"
  # the cap: a table over 24 (the sum of il edg work lint audit) is refused by every command and by `quota capped`
  boxrun CERASTES_BOX_JOBS_LINT=7 run il true
  expect "sum 25" 2 "adds up to 25 jobs, over the cap of 24"
  boxrun CERASTES_BOX_JOBS_LINT=7 quota capped
  expect "quota capped over the cap" 2 "adds up to 25 jobs, over the cap of 24"
  boxrun CERASTES_BOX_JOBS_AUDIT= run il true
  expect "a lane with no count" 2 "is not a job count"
  boxrun CERASTES_BOX_JOBS_BASE=24 run base true
  expect "base is outside the sum" 0 "CERASTES_JOBS=24 "
  # the window: refused outside 21:00-05:00 UTC, the window's counts inside
  boxrun CERASTES_BOX_QUOTA=window CERASTES_BOX_HOUR_UTC=12 run il true
  expect "window at 12" 2 "outside 21:00-05:00"
  boxrun CERASTES_BOX_QUOTA=window CERASTES_BOX_HOUR_UTC=21 run il true
  expect "window at 21" 0 "CERASTES_JOBS=32 "
  boxrun CERASTES_BOX_QUOTA=window CERASTES_BOX_HOUR_UTC=04 run il true
  expect "window at 04" 0 "CERASTES_JOBS=32 "
  boxrun CERASTES_BOX_QUOTA=window CERASTES_BOX_HOUR_UTC=05 run il true
  expect "window at 05" 2 "outside 21:00-05:00"
  boxrun CERASTES_BOX_QUOTA=bogus run il true
  expect "bogus quota" 2 "not capped or window"
  # `quota`: the table in force, and the switch (--dry-run says what it would write; the real run rewrites the file)
  boxrun quota
  expect "quota shows capped" 0 "quota: capped"
  expect "quota shows the counts" 0 "  work   6"
  boxrun CERASTES_BOX_HOUR_UTC=12 quota window
  expect "quota window at 12" 2 "the window is 21:00-05:00, not now"
  boxrun CERASTES_BOX_HOUR_UTC=22 quota window
  expect "quota window at 22 (dry)" 0 "export CERASTES_BOX_QUOTA=window"
  expect "quota window shows 32" 0 "  il     32"
  rc=0
  out="$(env -i PATH="$PATH" HOME="$HOME" CERASTES_BOX_HOUR_UTC=22 bash -c '. "$1" && exec bash "$2" quota window' _ "$envfile" "$self" 2>&1)" || rc=$?
  expect "quota window (real)" 0 "quota: window"
  if ! grep -q '^export CERASTES_BOX_QUOTA=window$' "$envfile" || [[ "$(grep -c CERASTES_BOX_QUOTA "$envfile")" != 1 ]]; then
    printf 'box_lane.sh --self-test: quota window did not rewrite the one CERASTES_BOX_QUOTA line:\n%s\n' "$(cat "$envfile")" >&2
    fail=1
  fi
  rc=0
  out="$(env -i PATH="$PATH" HOME="$HOME" bash -c '. "$1" && exec bash "$2" quota capped' _ "$envfile" "$self" 2>&1)" || rc=$?
  expect "quota capped (real)" 0 "quota: capped"
  if ! grep -q '^export CERASTES_BOX_QUOTA=capped$' "$envfile" || [[ "$(($(wc -l < "$tmpdir/box-quota.log")))" != 2 ]]; then
    printf 'box_lane.sh --self-test: quota capped did not rewrite the line or log twice:\n%s\n' "$(cat "$envfile")" >&2
    fail=1
  fi
  rm -r "${tmpdir:?}"
  return "$fail"
}

# The expected command lines, checked without a box: each subcommand under --dry-run, its output
# against the text written out here.
# shellcheck disable=SC2016
# (the expected lines hold a literal $HOME, which the box expands)
self_test() {
  local self out want fail=0
  self="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)/$(basename "${BASH_SOURCE[0]}")"
  check() {
    local label="$1" want_text="$2" got
    shift 2
    got="$(CERASTES_BOX=b@h CERASTES_BOX_KEY=/k CERASTES_BOX_DIR=d CERASTES_BOX_PREFIX=p- CERASTES_BOX_IMAGE=img \
      CERASTES_BOX_JOBS=4 bash "$self" --dry-run "$@" 2>/dev/null)"
    if [[ "$got" != "$want_text" ]]; then
      printf 'box_lane.sh --self-test: %s differs\n--- want\n%s\n--- got\n%s\n' "$label" "$want_text" "$got" >&2
      fail=1
    fi
  }
  want='+ ssh b@h: mkdir -p $HOME/d && (test -d $HOME/d/il || cp -a $HOME/d/work $HOME/d/il)
+ ssh b@h: docker inspect p-il >/dev/null 2>&1 || docker run -d --init --name p-il -v $HOME/d/il:/work/cerastes -e CERASTES_CI_PROFILE=ubuntu-26.04 -e CERASTES_JOBS=4 img sleep infinity'
  check setup "$want" setup il
  want='+ git bundle create /tmp/box_lane_x.bundle refs/tmp/x
+ scp -q -i /k /tmp/box_lane_x.bundle b@h:d.x.bundle
+ ssh b@h: git -C $HOME/d/edg fetch -q $HOME/d.x.bundle refs/tmp/x:refs/remotes/bundle/x && git -C $HOME/d/edg checkout -q -f --detach refs/remotes/bundle/x && git -C $HOME/d/edg log --oneline -1'
  TMPDIR=/tmp check ship "$want" ship edg refs/tmp/x
  want='+ ssh b@h: docker exec -e CERASTES_JOBS=4 -e CERASTES_BUILD_JOBS=4 p-edg bash -c cd\ /work/cerastes\ \&\&\ scripts/bootstrap.sh\ --build-only'
  check build "$want" build edg
  want='+ ssh b@h: docker exec -e CERASTES_JOBS=4 -e CERASTES_BUILD_JOBS=4 p-edg bash -c cd\ /work/cerastes\ \&\&\ .\ build/env.sh\ \&\&\ ninja\ -j4\ -C\ build/cmake'
  check build-fast "$want" build edg --fast
  want='+ ssh b@h: docker exec -e CERASTES_JOBS=4 -e CERASTES_BUILD_JOBS=4 p-work bash -c cd\ /work/cerastes\ \&\&\ .\ build/env.sh\ \&\&\ build/cerastes\ verify\ t.c\ --std=c23\ '
  check run "$want" run work build/cerastes verify t.c '--std=c23'
  want='+ GIT_INDEX_FILE=<tmp> git read-tree HEAD; git add -A; git write-tree; git commit-tree -p HEAD; git update-ref refs/tmp/s1'
  check snap "$want" snap s1
  want='+ GIT_INDEX_FILE=<tmp> git read-tree abc; git add -A -- a b; git write-tree; git commit-tree -p abc; git update-ref refs/tmp/s2'
  check snap-paths "$want" snap s2 abc -- a b
  # the real snap, with and without paths, in a scratch repository (an empty paths array must not trip `set -u`)
  local scratch
  scratch="$(mktemp -d "${TMPDIR:-/tmp}/box_lane_selftest.XXXXXX")"
  (
    cd "$scratch"
    git init -q .
    echo x > f
    git add f
    git -c user.name=t -c user.email=t@t commit -q -m init
    echo y > g
    export CERASTES_BOX_DIR=d CERASTES_BOX_PREFIX=p-
    [[ "$(bash "$self" snap t1)" == "refs/tmp/t1" ]] && [[ "$(bash "$self" snap t2 HEAD -- g)" == "refs/tmp/t2" ]] &&
      [[ "$(git ls-tree -r --name-only refs/tmp/t1 | tr '\n' ' ')" == "f g " ]] &&
      [[ "$(git ls-tree -r --name-only refs/tmp/t2 | tr '\n' ' ')" == "f g " ]]
  ) || {
    printf 'box_lane.sh --self-test: a real snap (no paths / paths) failed\n' >&2
    fail=1
  }
  rm -rf "$scratch"
  out="$(CERASTES_BOX=b@h CERASTES_BOX_DIR=d CERASTES_BOX_PREFIX=p- bash "$self" --dry-run build 'Bad Lane' 2>&1 || true)"
  want="box_lane.sh: lane name must be lower-case letters and digits: 'Bad Lane'"
  if [[ "$out" != "$want" ]]; then
    printf 'box_lane.sh --self-test: bad lane differs\n--- want\n%s\n--- got\n%s\n' "$want" "$out" >&2
    fail=1
  fi
  # a missing CERASTES_BOX_DIR or CERASTES_BOX_PREFIX is refused (exit 2) before anything runs
  local var rc other
  for var in CERASTES_BOX_DIR CERASTES_BOX_PREFIX; do
    rc=0
    if [[ "$var" == CERASTES_BOX_DIR ]]; then
      other=CERASTES_BOX_PREFIX=p-
    else
      other=CERASTES_BOX_DIR=d
    fi
    out="$(env -u CERASTES_BOX_DIR -u CERASTES_BOX_PREFIX "$other" \
      bash "$self" --dry-run ship edg refs/tmp/x 2>&1)" || rc=$?
    want="box_lane.sh: $var is not set (source the session's box.env first)"
    if [[ "$rc" != 2 || "$out" != "$want" ]]; then
      printf 'box_lane.sh --self-test: %s unset: want exit 2 and the message\n--- want\n%s\n--- got (exit %s)\n%s\n' \
        "$var" "$want" "$rc" "$out" >&2
      fail=1
    fi
  done
  quota_self_test || fail=1
  rc=0
  out="$(env -u CERASTES_BOX_DIR -u CERASTES_BOX_PREFIX bash "$self" --dry-run run work true 2>&1)" || rc=$?
  if [[ "$rc" != 2 ]]; then
    printf 'box_lane.sh --self-test: run with neither variable: want exit 2, got %s\n' "$rc" >&2
    fail=1
  fi
  if [[ "$fail" == 0 ]]; then
    echo "box_lane.sh --self-test: ok"
  fi
  return "$fail"
}

args=()
for a in "$@"; do
  case "$a" in
    --dry-run) dry=1 ;;
    *) args+=("$a") ;;
  esac
done
set -- "${args[@]+"${args[@]}"}"
[[ $# -gt 0 ]] || {
  usage
  exit 2
}
sub="$1"
shift
case "$sub" in
  -h | --help | --self-test | quota) ;;
  *) require_lane_env ;;
esac
case "$sub" in
  -h | --help) usage ;;
  --self-test) self_test ;;
  snap) [[ $# -ge 1 ]] || die "snap <name> [<base>] [-- <path>...]"; cmd_snap "$@" ;;
  setup) [[ $# -eq 1 ]] || die "setup <lane>"; cmd_setup "$@" ;;
  ship) [[ $# -eq 2 ]] || die "ship <lane> <ref>"; cmd_ship "$@" ;;
  build) [[ $# -ge 1 && $# -le 2 ]] || die "build <lane> [--fast]"; cmd_build "$@" ;;
  run) [[ $# -ge 2 ]] || die "run <lane> <command...>"; cmd_run "$@" ;;
  quota) [[ $# -le 1 ]] || die "quota [capped|window]"; cmd_quota "$@" ;;
  *) die "unknown subcommand '$sub' (see --help)" ;;
esac
