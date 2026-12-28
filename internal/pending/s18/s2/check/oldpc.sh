#!/usr/bin/env bash
# oldpc.sh look|prep|boot|update|smoke|part|status|fetch|clean: our lane ~/cerastes-lanes/s18 on the old computer, for the joint full check.
#   look                  read only: boot ID, load, memory, disk, zombies, lanes, our units
#   prep  [ref]           the lane (a clone of ~/cerastes-lanes/base, made if absent) at <ref>'s commit, brought over in a bundle
#   boot                  the FULL scripts/bootstrap.sh in the user unit cerastes-s18-boot (24 GB); returns at once
#   update [ref]          the lane at <ref>'s new commit, with no unit of ours running
#   smoke                 one small test file in both its modes, under 24 GB
#   part  <part> [ref]    one part (tests-K-of-7, never long) at 10 jobs in the user unit cerastes-s18-<part> (24 GB); returns at once
#   status, fetch         read the state; copy the logs to ./oldpc/
#   clean                 removes the lane ~/cerastes-lanes/s18 only (no unit of ours running)
set -euo pipefail

W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18
D=$W/build/s18/s2/edg-backend-check
O=$D/oldpc
B=mborland@192.168.1.167
SSH=(ssh -o BatchMode=yes -o ConnectTimeout=20)
SCP=(scp -q -o BatchMode=yes -o ConnectTimeout=20)

die() { printf 'oldpc.sh: %s\n' "$*" >&2; exit 1; }
box() { "${SSH[@]}" "$B" bash -s -- "$@"; }
full_ref() { git -C "$W" rev-parse --verify --symbolic-full-name "${1:-refs/heads/s18}"; }
commit_of() { git -C "$W" rev-parse --verify "$1^{commit}"; }

# shellcheck disable=SC2016
IDLE='
idle() {
  local busy
  busy=$(systemctl --user list-units --no-legend --state=active,activating,deactivating "cerastes-s18-*" | awk "{print \$1}")
  [[ -z "$busy" ]] || { echo "our unit is still running: $busy" >&2; return 1; }
}
'

# Run on the old computer: $1 ref, $2 commit.
# shellcheck disable=SC2016
CHECKOUT='
checkout_lane() {
  local ref=$1 C=$2 base=$HOME/cerastes-lanes/base L=$HOME/cerastes-lanes/s18
  [[ -d $L/.git ]] || git clone -q --no-checkout "$base" "$L"
  if [[ -e $HOME/cerastes-lanes/s18.bundle ]]; then
    git -C "$L" fetch -q "$HOME/cerastes-lanes/s18.bundle" "+$ref:refs/heads/s18-check"
  fi
  git -C "$L" checkout -q --detach "$C"
  git -C "$L" submodule sync -q --recursive
  local m=$base/.git/modules/third_party
  git -C "$L" submodule update -q --init --reference "$m/edg" -- third_party/edg
  git -C "$L" submodule update -q --init --reference "$m/silicon" -- third_party/silicon
  git -C "$L/third_party/silicon" submodule sync -q
  git -C "$L/third_party/silicon" submodule update -q --init --reference "$m/silicon/modules/silver" -- silver
  git -C "$L" submodule update -q --init --reference "$m/vlibc" -- third_party/vlibc
  rm -f "$HOME/cerastes-lanes/s18.bundle"
  git -C "$L" log -1 --oneline
  git -C "$L" submodule status --recursive
  [[ "$(git -C "$L" rev-parse HEAD)" == "$C" ]] || { echo "HEAD is not $C" >&2; return 1; }
  [[ -z "$(git -C "$L" status --porcelain)" ]] || { git -C "$L" status --short | head; echo "the lane is not clean" >&2; return 1; }
  if git -C "$L" submodule status --recursive | grep -q "^[-+U]"; then echo "a submodule is not at its pin" >&2; return 1; fi
  echo "lane ready at $C"
}
'

send_bundle() {
  local ref=$1 C=$2 base
  mkdir -p "$O"
  base=$("${SSH[@]}" "$B" 'git -C ~/cerastes-lanes/base rev-parse HEAD')
  git -C "$W" merge-base --is-ancestor "$base" "$C" || die "base's HEAD $base is not an ancestor of $C"
  rm -f "$O/s18.bundle"
  git -C "$W" bundle create -q "$O/s18.bundle" "^$base" "$ref"
  "${SCP[@]}" "$O/s18.bundle" "$B:cerastes-lanes/s18.bundle"
}

cmd=${1:-}
case $cmd in
look)
  box <<'EOF'
set -u
date -u; cat /proc/sys/kernel/random/boot_id; uptime; nproc; free -g; df -h ~
printf 'java %s z3 %s\n' "$(pgrep -c java)" "$(pgrep -c z3)"
docker ps --format '{{.Names}}\t{{.Status}}'
printf 'zombies %s\n' "$(ps -eo stat= | awk '$1 ~ /^Z/' | wc -l)"
ls -t ~/cerastes-lanes
systemctl --user list-units --no-legend "cerastes*"
EOF
  ;;

prep)
  ref=$(full_ref "${2:-}"); C=$(commit_of "$ref")
  send_bundle "$ref" "$C"
  box "$ref" "$C" <<EOF
set -euo pipefail
$IDLE
$CHECKOUT
idle
checkout_lane "\$1" "\$2"
EOF
  ;;

update)
  ref=$(full_ref "${2:-}"); C=$(commit_of "$ref")
  send_bundle "$ref" "$C"
  box "$ref" "$C" <<EOF
set -euo pipefail
$IDLE
$CHECKOUT
idle
checkout_lane "\$1" "\$2"
EOF
  ;;

boot)
  box <<EOF
set -euo pipefail
$IDLE
idle
L=\$HOME/cerastes-lanes/s18
[[ -d \$L/.git ]] || { echo "no lane: run prep" >&2; exit 1; }
mkdir -p "\$L/build"
cat /proc/sys/kernel/random/boot_id > "\$L/build/s18-boot-id"
rm -f "\$L/build/s18-boot.exit"
systemd-run --user -q --collect --unit=cerastes-s18-boot -p MemoryMax=24G -p MemorySwapMax=0 -p OOMPolicy=stop --working-directory="\$L" \
  --setenv=CERASTES_CLANG_MAJOR=21 --setenv=CERASTES_GCC_MAJOR=16 --setenv=CERASTES_BUILD_JOBS=12 \
  bash -c 'date -u +%FT%TZ > build/s18-boot-start; nice -n 5 scripts/bootstrap.sh > build/s18-boot.log 2>&1; echo \$? > build/s18-boot.exit; date -u +%FT%TZ >> build/s18-boot.exit'
echo started cerastes-s18-boot
EOF
  ;;

smoke)
  box <<EOF
set -euo pipefail
$IDLE
idle
L=\$HOME/cerastes-lanes/s18
[[ "\$(head -1 "\$L/build/s18-boot.exit" 2>/dev/null)" == 0 ]] || { echo "the bootstrap has not ended with 0" >&2; exit 1; }
systemd-run --user --scope -q -p MemoryMax=24G -p MemorySwapMax=0 --working-directory="\$L" timeout 1200 python3 scripts/run_tests.py -j 2 tests/scalar/abs_value.c
git -C "\$L" log -1 --oneline
git -C "\$L" status --porcelain | head -3
EOF
  ;;

part)
  P=${2:?part}; ref=$(full_ref "${3:-}"); C=$(commit_of "$ref")
  [[ "$P" =~ ^tests-[1-7]-of-7$ ]] || die "not a part of this machine: $P"
  box "$C" "$P" <<EOF
set -euo pipefail
$IDLE
C=\$1 P=\$2 L=\$HOME/cerastes-lanes/s18
[[ "\$(git -C "\$L" rev-parse HEAD)" == "\$C" ]] || { echo "the lane is not at \$C: run update" >&2; exit 1; }
[[ -z "\$(git -C "\$L" status --porcelain)" ]] || { echo "the lane is not clean" >&2; exit 1; }
[[ "\$(head -1 "\$L/build/s18-boot.exit" 2>/dev/null)" == 0 ]] || { echo "the bootstrap has not ended with 0" >&2; exit 1; }
[[ ! -e "\$L/build/s18-\$P.log" ]] || { echo "part \$P ran already" >&2; exit 1; }
idle
date -u; uptime; free -g | head -2
(( \$(pgrep -c java || true) == 0 )) || { echo "java runs on this machine already: look first" >&2; exit 1; }
cat /proc/sys/kernel/random/boot_id > "\$L/build/s18-boot-id"
systemd-run --user -q --collect --unit="cerastes-s18-\$P" -p MemoryMax=24G -p MemorySwapMax=0 -p OOMPolicy=continue --working-directory="\$L" \
  --setenv=CERASTES_CHECK_KEEP_GOING=1 --setenv=CERASTES_JOBS=10 --setenv=CERASTES_CHECK_PART="\$P" --setenv=PYTHONUNBUFFERED=1 \
  bash -c 'date -u +%FT%TZ > build/s18-\$CERASTES_CHECK_PART.start; nice -n 5 scripts/check.sh > build/s18-\$CERASTES_CHECK_PART.log 2>&1; echo \$? > build/s18-\$CERASTES_CHECK_PART.exit; date -u +%FT%TZ >> build/s18-\$CERASTES_CHECK_PART.exit'
echo "started part \$P at \$C"
EOF
  ;;

status)
  box <<'EOF'
set -u
L=$HOME/cerastes-lanes/s18
date -u; uptime; free -g | head -2
[[ -d $L ]] || { echo "no lane"; exit 0; }
git -C "$L" log -1 --oneline
printf 'boot id at start %s, now %s\n' "$(cat "$L/build/s18-boot-id" 2>/dev/null)" "$(cat /proc/sys/kernel/random/boot_id)"
systemctl --user list-units --no-legend "cerastes-s18-*"
for u in $(systemctl --user list-units --no-legend "cerastes-s18-*" | awk '{print $1}'); do
  systemctl --user show "$u" -p MemoryCurrent -p MemoryPeak | tr '\n' ' '; echo
  grep -E '^oom' "/sys/fs/cgroup$(systemctl --user show "$u" -p ControlGroup --value)/memory.events" | tr '\n' ' '; echo
done
[[ -e $L/build/s18-boot.exit ]] && printf 'boot: exit and end %s\n' "$(tr '\n' ' ' < "$L/build/s18-boot.exit")"
any=0
for log in "$L"/build/s18-tests-*.log; do
  [[ -e $log ]] || continue
  any=1
  p=${log##*/s18-}; p=${p%.log}
  echo "=== part $p: started $(cat "$L/build/s18-$p.start" 2>/dev/null), exit and end $(tr '\n' ' ' 2>/dev/null < "$L/build/s18-$p.exit")"
  grep '^==== ' "$log"
  printf 'PASS lines %s, FAIL lines %s\n' "$(grep -c '^PASS' "$log")" "$(grep -c '^FAIL' "$log")"
  awk '/^FAIL/ { on = 1; print; next } on && /^      / { print; next } { on = 0 }' "$log"
  grep -E 'passed, [0-9]+ failed|check\.sh:' "$log" | tail -20
  echo '--- tail'; tail -5 "$log"
done
if [[ $any == 0 && -e $L/build/s18-boot.log ]]; then echo '--- boot log tail'; tail -8 "$L/build/s18-boot.log"; fi
EOF
  ;;

fetch)
  mkdir -p "$O"
  "${SCP[@]}" "$B:cerastes-lanes/s18/build/s18-*" "$O/"
  ls -l "$O"
  ;;

clean)
  box <<EOF
set -euo pipefail
$IDLE
idle
rm -rf "\$HOME/cerastes-lanes/s18" "\$HOME/cerastes-lanes/s18.bundle"
ls -t "\$HOME/cerastes-lanes"
printf 'zombies %s\n' "\$(ps -eo stat= | awk '\$1 ~ /^Z/' | wc -l)"
df -h ~
EOF
  rm -f "$O"/*.bundle
  ;;

*)
  die "usage: oldpc.sh look|prep|boot|update|smoke|part|status|fetch|clean"
  ;;
esac
