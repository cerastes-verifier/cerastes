// expect: rejected cerastes-ghost @ L15
// expect: native-ok
// mode: c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16: a lemma that overloads an ordinary function declared before it (the set mixes a spec-only and a real routine: item 16's "a name nothing else declares", closing the fork's B5 gap)
// Pre-registered from record 0074 (Part L), before any run: one rejection `cerastes-ghost` at the marked line (a lemma that overloads an ordinary function declared before it (the set mixes a spec-only and a real routine: item 16's "a name nothing else declares", closing the fork's B5 gap)). UNSURE: the line (the lemma's) and the tag (`cerastes-ghost`). the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

int ov(int x)
{
  return x;
}

CERASTES_LEMMA(void ov(long x) { })  // <- here
