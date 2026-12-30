#!/usr/bin/env bash
# h.sh <file..>: hook runs of js2 and base, both libraries, first error line
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s3
. /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/env.sh >/dev/null 2>&1
one() {
  f=$1; b=$(basename $f .cpp); out="== $b"
  for drv in js2 base; do for lib in gnu cxx; do
    l=""; [ $lib = cxx ] && l="--stdlib=libc++"
    r=$($S/frozen/$drv/cerastes verify $l --cerastes_verify_selftest=silicon_timeout $f 2>&1)
    if grep -q 'did not finish within 0 seconds' <<<"$r"; then m="ACCEPTED"; else m=$(grep -m1 -i 'error' <<<"$r" | sed 's/^[^ ]*: //' | cut -c1-${W:-190}); fi
    out="$out
  $drv $lib: $m"
  done; done
  echo "$out"
}
export -f one; export S W
printf '%s\n' "$@" | xargs -P 8 -I{} bash -c 'one {}'
