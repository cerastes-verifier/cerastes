// expect: rejected cerastes-ghost @ L10
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16: a `static` lemma (EDG accepts it; a lemma has external linkage and a name nothing else declares)
// Pre-registered from record 0074 (Part L), before any run: one rejection `cerastes-ghost` at the marked line (a `static` lemma (EDG accepts it; a lemma has external linkage and a name nothing else declares)). the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(static void st(int x) { })  // <- here

int keep(int x)
{
  return x;
}
