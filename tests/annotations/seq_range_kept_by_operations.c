// expect: verified
// expect: native-ok
// mode: c23, c++20
// twin-exempt: no C program can violate the implied element-range requires (every sequence is built by operations that keep the range, item 2 types every operand): its must-fail twins are the Viper ones, tests/viper-smoke/memory/s60_a_reverse_no_requires_fail.vpr, s60_a_sum_no_requires_fail.vpr and s60_a_range_elem_fail.vpr
// Pins: 0074 item 4: "the other operations keep" the element range: each application of `head_or_zero` (a `pure` function over a `cerastes_seq(signed char)`, whose implied `requires` is a row of the application) to a sequence built by `_take`, `_drop`, `_concat`, `?:`, `_of` and `_empty` from a parameter's elements holds, so none of them can produce an element outside `signed char`
// Pre-registered from record 0074 (Part A), before any run: verifies in both modes (no must-fail C twin: no C program can violate the implied requires, item 4; the Viper twin of the range's use is tests/viper-smoke/memory/s60_a_range_elem_fail.vpr)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int head_or_zero(cerastes_seq(signed char) s)
    CERASTES_ENSURES(r, -128 <= r && r <= 127)
{
  return cerastes_seq_len(s) == 0 ? 0 : cerastes_seq_at(s, 0);
}

CERASTES_PURE int by_take(cerastes_seq(signed char) a, size_t n)
    CERASTES_REQUIRES(n <= cerastes_seq_len(a))
    CERASTES_ENSURES(r, -128 <= r && r <= 127)
{
  return head_or_zero(cerastes_seq_take(a, n));
}

CERASTES_PURE int by_drop(cerastes_seq(signed char) a, size_t n)
    CERASTES_REQUIRES(n <= cerastes_seq_len(a))
    CERASTES_ENSURES(r, -128 <= r && r <= 127)
{
  return head_or_zero(cerastes_seq_drop(a, n));
}

CERASTES_PURE int by_concat(cerastes_seq(signed char) a, cerastes_seq(signed char) b)
    CERASTES_ENSURES(r, -128 <= r && r <= 127)
{
  return head_or_zero(cerastes_seq_concat(a, b));
}

CERASTES_PURE int by_cond(cerastes_seq(signed char) a, cerastes_seq(signed char) b, int c)
    CERASTES_ENSURES(r, -128 <= r && r <= 127)
{
  return head_or_zero(c ? a : b);
}

CERASTES_PURE int by_of(void)
    CERASTES_ENSURES(r, -128 <= r && r <= 127)
{
  return head_or_zero(cerastes_seq_concat(cerastes_seq_of(signed char, -128, 127), cerastes_seq_empty(signed char)));
}
