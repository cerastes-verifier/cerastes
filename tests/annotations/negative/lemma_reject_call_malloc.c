// expect: rejected cerastes-ghost @ L14
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16: a call of `malloc` in a lemma (a lemma writes no memory and allocates nothing)
// Pre-registered from record 0074 (Part L), before any run: one rejection `cerastes-ghost` at the marked line (a call of `malloc` in a lemma (a lemma writes no memory and allocates nothing)). UNSURE: `malloc`'s result is unused; the reader may report the allocation as its own tag (`cerastes-ghost` here). the first run may correct an expect line by hand (question 160) with the reason written in this header. The call is discarded as `(void)!malloc(4)`, not bare or `(void)malloc(4)`: macOS's `malloc` is `warn_unused_result` (CI run 49439487127) and EDG warns (call_result_should_be_used) even through a `(void)` cast, like gcc; the rejection is then item 16's expression-statement rule, at the same line.
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

CERASTES_LEMMA(void lem(int x)
    CERASTES_REQUIRES(0 <= x && x < 1000)
{
  (void)!malloc(4);  // <- here
})

int keep(int x)
{
  return x;
}
