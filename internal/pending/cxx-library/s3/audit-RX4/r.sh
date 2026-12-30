#!/usr/bin/env bash
# r.sh <file..>: j5 and base (my copies that read fx/ as a system directory), libstdc++ and libc++; then compilers
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s3
. /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/env.sh >/dev/null 2>&1
A=$S/audit-RX4; DRV="${DRV:-j5 base}"; LIBS="${LIBS:-gnu cxx}"; export S A DRV LIBS NOCC
one() {
  f=$1; b=$(basename $f .cpp); out="$b |"
  for drv in $DRV; do prev=""; for lib in $LIBS; do
    l=""; [ $lib = cxx ] && l="--stdlib=libc++"
    r=$(timeout 100 $A/drv-$drv/cerastes verify $l --cerastes_verify_selftest=system_fixture --cerastes_verify_selftest=silicon_timeout $f 2>&1)
    if grep -q 'did not finish within 0 seconds' <<<"$r"; then m="A"; elif grep -m1 'error' <<<"$r" | grep -q 'record 0084 C9'; then m="C9"; else m=$(grep -m1 -i 'error' <<<"$r" | sed 's/.*error[^:]*: //; s/.*error #*//' | cut -c1-90); [ -z "$m" ] && m="?$(head -c 120 <<<"$r")"; fi
    [ "$m" = "$prev" ] && m="="; prev=$m; out="$out $drv/$lib:$m"
  done; done
  if [ -z "$NOCC" ]; then d=$A/bin
  printf '#include "%s"\n#include <cstdio>\nint main() { std::printf("%%d", (int)f(1)); }\n' $f > $d/$b.main.cpp
  out="$out |"; prev=""
  for c in "g++-16" "clang++-21"; do
    x=$d/$b.$c
    if $c -std=c++20 -w -I$S/j5-wt/include -isystem $A/fx $d/$b.main.cpp -o $x 2>$x.log; then out="$out $(timeout 10 $x)"; rm -f $x $x.log; else m="ERR($(grep -m1 error $x.log | sed 's/.*error: //' | cut -c1-90))"; [ "$m" = "$prev" ] && m="="; prev=$m; out="$out $m"; fi
  done; fi
  echo "$out"
}
export -f one
printf '%s\n' "$@" | xargs -P ${J:-5} -I{} bash -c 'one {}'
