// expect: rejected cerastes-ghost @ L14
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16: a write to memory in a lemma (`*p = 1`)
// Pre-registered from record 0074 (Part L), before any run: one rejection `cerastes-ghost` at the marked line (a write to memory in a lemma (`*p = 1`)). UNSURE: the line is the statement's; the tag `cerastes-ghost` (a lemma body statement that is no accepted form). the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void lem(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  *p = 1;  // <- here
})

int keep(int x)
{
  return x;
}
