// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 item 6, an argument: the length as the argument of a `pure` function of `size_t` gets the `conversion` row, discharged by the stated bound
// Pre-registered from record 0074 (Part A), before any run: verifies in both modes (twin: negative/seq_len_argument_unbounded.c)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE size_t same(size_t n)
    CERASTES_ENSURES(r, r == n)
{
  return n;
}

CERASTES_PURE size_t through(cerastes_seq(int) s)
    CERASTES_REQUIRES(cerastes_seq_len(s) < 1000)
{
  return same(cerastes_seq_len(s));
}

void use_through(void)
{
  CERASTES_CHECK(through(cerastes_seq_empty(int)) == 0);
}
