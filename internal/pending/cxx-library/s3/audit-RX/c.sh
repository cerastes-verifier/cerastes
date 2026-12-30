#!/usr/bin/env bash
# c.sh <file..>: compile with a main that prints f(1)
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s3
I=$S/js-wt/include
export I
one() {
  f=$1; b=$(basename $f .cpp); d=$S/audit-RX/bin; mkdir -p $d; out="== $b:"
  printf '#include "%s"\n#include <cstdio>\nint main() { std::printf("%%d", (int)f(1)); }\n' $f > $d/$b.main.cpp
  for c in "g++-16 -O0" "g++-16 -O2" "g++-15 -O0" "clang++-21 -O0" "clang++-21 -O2" "clang++-21 -stdlib=libc++ -O0"; do
    x=$d/$b.$(tr -c 'a-z0-9\n' _ <<<"$c")
    if $c -std=c++20 -w -I$I $d/$b.main.cpp -o $x 2>$x.log; then out="$out [$c]=$(timeout 10 $x)"; else out="$out [$c]=ERR($(grep -m1 error $x.log | sed 's/.*error: //' | cut -c1-90))"; fi
  done
  echo "$out"
}
export -f one; export S
printf '%s\n' "$@" | xargs -P 8 -I{} bash -c 'one {}'
