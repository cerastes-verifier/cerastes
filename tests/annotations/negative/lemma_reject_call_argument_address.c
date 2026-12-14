// expect: rejected cerastes-ghost @ L19
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16: a pointer argument of a lemma call that is no pointer variable (`&v`; record 0069 item 4's rule: a pointer argument is a pointer variable)
// Pre-registered from record 0074 (Part L), before any run: one rejection `cerastes-ghost` at the marked line (a pointer argument of a lemma call that is no pointer variable (`&v`; record 0069 item 4's rule: a pointer argument is a pointer variable)). UNSURE: the tag (`cerastes-ghost` or the annotation reader's pointer-argument tag) and the line. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void peek(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
})

int use(void)
{
  int v = 1;
  CERASTES_GHOST(peek(&v));  // <- here
  return v;
}
