// expect: rejected cerastes-ghost @ L10
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16 (f): a lemma with an unnamed parameter (item 16 (f): fail closed)
// Pre-registered from record 0074 item 16 (session 4, settled before Part L's code), before any run: one rejection `cerastes-ghost` at the marked line (a lemma with an unnamed parameter (item 16 (f): fail closed)). UNSURE: the line (the lemma's declarator line; the report puts it at the parameter, the same line); C23 and C++ both allow an unnamed parameter in a definition. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void un(int) { })  // <- here

int keep(int x)
{
  return x;
}
