#!/bin/sh
# compiler measurement only (no verifier): the 13 positives under -Wall -Wextra -Werror, as the harness's native-ok does
cd /work/cerastes
for f in build/s0/parta2/ptr_arith_*.c; do
  case $f in *_add_bounds*|*_add_param_past*|*_sub_before*|*_add_null*|*_add_after*|*_diff_two*|*_diff_distinct*|*_order_two*|*_deref_add_one*|*_deref_one_past_p*|*_member_past*|*_global_add_past*|*_struct_elem_past*|*_reject_*|*_diff_two*) continue;; esac
  for comp in clang gcc; do
    if [ $comp = clang ]; then CC=/usr/bin/clang-21; CXX=/usr/bin/clang++-21; else CC=/usr/bin/gcc-16; CXX=/usr/bin/g++-16; fi
    out=$($CC -x c -std=c23 -Wall -Wextra -Werror -U__CERASTES__ -I include -I third_party/vlibc/include -c -o /dev/null $f 2>&1); rc=$?
    printf '%s\t%s\tc23\trc=%s\t%s\n' "$f" $comp $rc "$(printf '%s' "$out" | head -3 | tr '\n' ' ')"
    out=$($CXX -x c++ -std=c++20 -Wall -Wextra -Werror -U__CERASTES__ -I include -I third_party/vlibc/include -c -o /dev/null $f 2>&1); rc=$?
    printf '%s\t%s\tc++20\trc=%s\t%s\n' "$f" $comp $rc "$(printf '%s' "$out" | head -3 | tr '\n' ' ')"
  done
done
