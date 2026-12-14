// expect: rejected cerastes-ghost @ L18
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16: two lemma calls joined by a comma in one ghost statement (`G` is one call of a lemma, nothing else)
// Pre-registered from record 0074 (Part L), before any run: one rejection `cerastes-ghost` at the marked line (two lemma calls joined by a comma in one ghost statement (`G` is one call of a lemma, nothing else)). UNSURE: the tag and that the reader refuses a comma expression of calls rather than reading its parts. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void lem(int x)
    CERASTES_REQUIRES(0 <= x)
{
})

int use(int x)
    CERASTES_REQUIRES(0 <= x)
{
  CERASTES_GHOST(lem(x), lem(x));  // <- here
  return x;
}
