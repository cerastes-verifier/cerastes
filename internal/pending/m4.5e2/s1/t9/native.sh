cd /work/cerastes
for f in build/e2-t9/n/ptr_arith_copy_sub.c; do
  for comp in clang gcc; do
    if [ $comp = clang ]; then CC=/usr/bin/clang-21; CXX=/usr/bin/clang++-21; else CC=/usr/bin/gcc-16; CXX=/usr/bin/g++-16; fi
    out=$($CC -x c -std=c23 -Wall -Wextra -Werror -U__CERASTES__ -I include -I third_party/vlibc/include -c -o /dev/null $f 2>&1); rc=$?
    printf 'NATIVE %s\t%s\tc23\trc=%s\t%s\n' "$f" $comp $rc "$(printf '%s' "$out" | head -3 | tr '\n' ' ')"
    out=$($CXX -x c++ -std=c++20 -Wall -Wextra -Werror -U__CERASTES__ -I include -I third_party/vlibc/include -c -o /dev/null $f 2>&1); rc=$?
    printf 'NATIVE %s\t%s\tc++20\trc=%s\t%s\n' "$f" $comp $rc "$(printf '%s' "$out" | head -3 | tr '\n' ' ')"
  done
done
