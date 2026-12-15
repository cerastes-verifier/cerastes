// expect: rejected cerastes-ghost @ L14
// expect: native-ok
// mode: c23, c++20; platform: linux
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16: a call of `malloc` in a lemma (a lemma writes no memory and allocates nothing)
// Pre-registered from record 0074 (Part L), before any run: one rejection `cerastes-ghost` at the marked line (a call of `malloc` in a lemma (a lemma writes no memory and allocates nothing)). UNSURE: `malloc`'s result is unused; the reader may report the allocation as its own tag (`cerastes-ghost` here). the first run may correct an expect line by hand (question 160) with the reason written in this header. Platform: macOS's `malloc` is `warn_unused_result` and EDG warns (call_result_should_be_used) even through a `(void)` cast, so this bare call is a Linux-only pin; its sibling lemma_reject_call_malloc.c covers macOS through the expression-statement rule; this file keeps the call rule on an allocation pinned on Linux.
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

CERASTES_LEMMA(void lem(int x)
    CERASTES_REQUIRES(0 <= x && x < 1000)
{
  malloc(4);  // <- here
})

int keep(int x)
{
  return x;
}
