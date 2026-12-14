// expect: rejected cerastes-ghost @ L13
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16: a `CERASTES_GHOST` local inside a lemma (the body is ghost already: writing the mark is a second spelling of every form; the edg-backend's B5)
// Pre-registered from record 0074 (Part L), before any run: one rejection `cerastes-ghost` at the marked line (a `CERASTES_GHOST` local inside a lemma (the body is ghost already: writing the mark is a second spelling of every form; the edg-backend's B5)). the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void lem(int x)
    CERASTES_REQUIRES(0 <= x && x < 1000)
{
  CERASTES_GHOST(int g = x);  // <- here
})

int keep(int x)
{
  return x;
}
