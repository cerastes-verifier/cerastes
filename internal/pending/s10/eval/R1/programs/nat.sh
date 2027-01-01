#!/bin/zsh
# nat.sh <file>... : build each file with gcc-16 and Apple clang as C23 (NATCXX=1: as C++20 too), -O0 and -O2, no sanitizers;
# one line a build: exit status of the run, number of warnings and the first two.  NATSAN=1 adds ASan+UBSan.
W=/Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10
inc=(-I $W/build/s10/frozen/eval/src/include -I $W/build/s10/frozen/eval/vlibc/include)
san=()
[[ -n "$NATSAN" ]] && san=(-g -fsanitize=address,undefined -fno-sanitize-recover=all)
ccs=("gcc-16 -x c -std=c23" "clang -x c -std=c23")
[[ -n "$NATCXX" ]] && ccs+=("g++-16 -x c++ -std=c++20" "clang++ -x c++ -std=c++20")
for f in "$@"; do
  for cc in $ccs; do
    for o in -O0 -O2; do
      b=${f:a:r}.nat.bin
      if ${=cc} $o $san $inc $NATOPTS $f -o $b 2>${f:r}.nat.err; then
        out=$($b 2>&1 | grep -E "runtime error|ERROR: AddressSanitizer|^[0-9-]" | head -2 | cut -c1-160 | tr '\n' ' '); $b >/dev/null 2>&1; st=$?
        echo "${f:t} | ${cc%% *} ${cc##* } $o | exit $st | $out| $(grep -c 'warning:' ${f:r}.nat.err) w: $(grep 'warning:' ${f:r}.nat.err | head -2 | sed -e 's|^[^ ]*: warning: ||' | cut -c1-110 | tr '\n' ';')"
      else
        echo "${f:t} | ${cc%% *} ${cc##* } $o | BUILD FAIL: $(grep 'error' ${f:r}.nat.err | head -1 | sed -e 's|^[^ ]*: ||' | cut -c1-140)"
      fi
      rm -f $b
    done
  done
done
