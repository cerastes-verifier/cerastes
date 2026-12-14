// expect: error overflow @ L20
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 18 (a call's rows at the ghost statement: the argument is evaluated with the checked-integer rows): the argument `k + 1` of a lemma call overflows for `k == INT_MAX` (one error at the ghost statement; the lemma's own `requires 0 <= m` holds there for every `k` that does not overflow)
// Pre-registered from record 0074 (Part L), mutation lane (test-mutator-mut, before any run): one error, category `overflow` at the marked line (`k + 1` with `k` only known to be non-negative). the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

CERASTES_LEMMA(void nonneg(int m)
    CERASTES_REQUIRES(0 <= m)
    CERASTES_ENSURES(0 <= m)
{
})

void use_nonneg([[maybe_unused]] int k)
    CERASTES_REQUIRES(0 <= k)
{
  CERASTES_GHOST(nonneg(k + 1));  // <- here
  CERASTES_CHECK(0 <= k + 1);
}
