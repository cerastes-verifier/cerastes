// expect: error overflow @ L13
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 items 16 and 18 (the well-formedness rows of a lemma's contract, `lemma_dbl_requires_overflow.c`'s twin for the `ensures`): `n + 1` in the lemma's `ensures` overflows for `n == INT_MAX` (one error at the `ensures` line; the body is empty and the `ensures` holds for every unbounded `n`)
// Pre-registered from record 0074 (Part L), mutation lane (test-mutator-mut, before any run): one error, category `overflow` at the marked line (the `requires` bounds `n` below only). the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

CERASTES_LEMMA(void grows(int n)
    CERASTES_REQUIRES(0 <= n)
    CERASTES_ENSURES(n < n + 1)  // <- here
{
})

void use_grows([[maybe_unused]] int k)
    CERASTES_REQUIRES(0 <= k && k < INT_MAX)
{
  CERASTES_GHOST(grows(k));
}
