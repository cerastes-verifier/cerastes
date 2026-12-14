// expect: error overflow @ L20
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 18 (the contract's well-formedness of a lemma, as a function's: `guard_swapped_requires_overflow.c`): an operator in a lemma's `requires` that can overflow fails its row at the `requires` line (one error; callers assume the clause, which is true for the unbounded integers)
// Pre-registered from record 0074 (Part L), before any run: one error, category `overflow` at the marked line (the lemma's own `requires` evaluates `n + 2147483647` before bounding `n`). UNSURE: the row is reported at the lemma's `requires` line (the `__wf` method of the contract) and the call in `use_dbl` adds no error. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

CERASTES_PURE int dbl(int n)
    CERASTES_REQUIRES(0 <= n && n <= 1000)
    CERASTES_ENSURES(r, 0 <= r && r <= 2 * n)
    CERASTES_DECREASES(n)
{
  return n == 0 ? 0 : 2 + dbl(n - 1);
}

CERASTES_LEMMA(void dbl_is_twice(int n)
    CERASTES_REQUIRES(n + 2147483647 > 0 && 0 <= n && n <= 1000)  // <- here
    CERASTES_ENSURES(dbl(n) == 2 * n)
    CERASTES_DECREASES(n)
{
  if (n != 0) {
    dbl_is_twice(n - 1);
  }
})

int use_dbl(int k)
    CERASTES_REQUIRES(0 <= k && k <= 1000)
    CERASTES_ENSURES(r, r == 2 * k)
{
  CERASTES_GHOST(dbl_is_twice(k));
  CERASTES_CHECK(dbl(k) == 2 * k);
  return k + k;
}
