#!/usr/bin/env bash
mkdir -p /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s3/audit-RX2/bin
# r.sh <file..>: one compact line per program: js2 gnu/cxx, base gnu/cxx (A accepted, C9, or the message), then compilers (NOCC=1: none)
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s3
. /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/env.sh >/dev/null 2>&1
I=$S/edg-backend-X3/xs6-wt/include; DRV="${DRV:-xs6 base}"; export I DRV
one() {
  f=$1; b=$(basename $f .cpp); d=$S/audit-RX2/bin; out="$b |"
  for drv in $DRV; do prev=""; for lib in gnu cxx; do
    l=""; [ $lib = cxx ] && l="--stdlib=libc++"
    r=$($S/frozen/$drv/cerastes verify $l --cerastes_verify_selftest=silicon_timeout $f 2>&1)
    if grep -q 'did not finish within 0 seconds' <<<"$r"; then m="A"; elif grep -m1 'error' <<<"$r" | grep -q 'record 0084 C9'; then m="C9"; else m=$(grep -m1 -i 'error' <<<"$r" | sed 's/.*error[^:]*: //; s/.*error #*//' | cut -c1-${W:-80}); fi
    [ "$m" = "$prev" ] && m="="; prev=$m; out="$out $drv/$lib:$m"
  done; done
  if [ -z "$NOCC" ]; then
  printf '#include "%s"\n#include <cstdio>\nint main() { std::printf("%%d", (int)f(1)); }\n' $f > $d/$b.main.cpp
  out="$out |"; prev=""
  for c in "g++-16 -O0" "g++-15 -O0" "clang++-21 -O0" "clang++-21 -stdlib=libc++ -O0"; do
    x=$d/$b.$(tr -c 'a-z0-9\n' _ <<<"$c")
    if $c -std=c++20 -w -I$I $d/$b.main.cpp -o $x 2>$x.log; then out="$out $(timeout 10 $x)"; else m="ERR($(grep -m1 error $x.log | sed 's/.*error: //' | cut -c1-70))"; [ "$m" = "$prev" ] && m="="; prev=$m; out="$out $m"; fi
  done; fi
  echo "$out"
}
export -f one; export S W NOCC
printf '%s\n' "$@" | xargs -P 8 -I{} bash -c 'one {}'
