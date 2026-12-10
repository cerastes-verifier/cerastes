// expect: verified
// expect: native-ok
// mode: c23, c++20
// twin-exempt: no C program can violate the implied element-range requires (every sequence is built by operations that keep the range, item 2 types every operand): its must-fail twins are the Viper ones, tests/viper-smoke/memory/s60_a_wf_no_fact_sum_fail.vpr, s60_a_sum_no_requires_fail.vpr and s60_a_range_elem_fail.vpr
// Pins: 0074 item 4 ("Where a contract's well-formedness is checked"): a sequence-valued application `seq_sum(fill(n))` in a `requires` and in an `ensures` of an ordinary function: the implied `requires` of `seq_sum` (every element in `int`'s range, a bound on the length) is a row of the application in the contract's well-formedness, and holds because `fill`'s result carries its element range and its written length; without that the contract would be a false alarm. Getters' own fact (`node_values(n)`, a getter's written `ensures` unknown there) is Part B's test; here the application is of a `pure` function, whose range comes with its implied `ensures` (the Viper twins: tests/viper-smoke/memory/s60_a_wf_no_fact_sum_fail.vpr, s60_a_wf.vpr)
// Pre-registered from record 0074 (Part A), before any run: verifies in both modes (no must-fail C twin: no C program can violate the implied requires, item 4)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes_seq(int) fill(size_t n)
    CERASTES_ENSURES(r, cerastes_seq_len(r) == n)
    CERASTES_DECREASES(n)
{
  return n == 0 ? cerastes_seq_empty(int) : cerastes_seq_concat(fill(n - 1), cerastes_seq_of(int, 1));
}

CERASTES_PURE long long seq_sum(cerastes_seq(int) s)
    CERASTES_REQUIRES(cerastes_seq_len(s) < 1000000)
    CERASTES_ENSURES(r, -2147483648LL * (long long)cerastes_seq_len(s) <= r && r <= 2147483647LL * (long long)cerastes_seq_len(s))
    CERASTES_DECREASES(cerastes_seq_len(s))
{
  return cerastes_seq_len(s) == 0 ? 0 : cerastes_seq_at(s, 0) + seq_sum(cerastes_seq_drop(s, 1));
}

void in_requires(size_t n)
    CERASTES_REQUIRES(n < 1000000 && seq_sum(fill(n)) <= 2147483647LL * (long long)n)
{
  (void)n;
}

int in_ensures(size_t n)
    CERASTES_REQUIRES(n < 1000000)
    CERASTES_ENSURES(r, r == 0 && seq_sum(fill(n)) >= -2147483648LL * (long long)n)
{
  (void)n;
  return 0;
}
