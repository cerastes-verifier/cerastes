cd /work/cerastes/build/s6b/t
for f in *.c *.cpp; do
  for m in c23 c++20; do
    case $f in *.cpp) [ $m = c23 ] && continue;; esac
    echo "=== $f $m"; ../../e2-frozen/cerastes verify $f --std=$m 2>&1 | grep -E "error|verified|Error" | cut -c1-230
  done
done
cd /work/cerastes
for f in build/s6b/t/ptr_arith_add_param.c build/s6b/t/ptr_arith_diff.c build/s6b/t/ptr_arith_addr_of_deref.c; do
  for comp in clang gcc; do
    if [ $comp = clang ]; then CC=/usr/bin/clang-21; CXX=/usr/bin/clang++-21; else CC=/usr/bin/gcc-16; CXX=/usr/bin/g++-16; fi
    out=$($CC -x c -std=c23 -Wall -Wextra -Werror -U__CERASTES__ -I include -I third_party/vlibc/include -c -o /dev/null $f 2>&1); rc=$?
    printf 'NATIVE %s\t%s\tc23\trc=%s\t%s\n' "$f" $comp $rc "$(printf '%s' "$out" | head -3 | tr '\n' ' ')"
    case $f in *addr_of_deref*) continue;; esac
    out=$($CXX -x c++ -std=c++20 -Wall -Wextra -Werror -U__CERASTES__ -I include -I third_party/vlibc/include -c -o /dev/null $f 2>&1); rc=$?
    printf 'NATIVE %s\t%s\tc++20\trc=%s\t%s\n' "$f" $comp $rc "$(printf '%s' "$out" | head -3 | tr '\n' ' ')"
  done
done
