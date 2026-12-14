// expect: rejected cerastes-ghost @ L18
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16: a lemma call written with `CERASTES_GHOST` inside a lemma's body (inside a lemma the call is plain: the body is ghost already)
// Pre-registered from record 0074 (Part L), before any run: one rejection `cerastes-ghost` at the marked line (a lemma call written with `CERASTES_GHOST` inside a lemma's body (inside a lemma the call is plain: the body is ghost already)). UNSURE: EDG may refuse the nested ghost attribute first (`spec_only_two_attributes` or `spec_only_starts_with_attribute`), then the tag changes and the line stays; if EDG accepts it the cerastes sweep reports it as a spec-only statement inside spec-only code. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void inner(int x)
    CERASTES_REQUIRES(0 <= x)
{
})

CERASTES_LEMMA(void outer(int x)
    CERASTES_REQUIRES(0 <= x)
{
  CERASTES_GHOST(inner(x));  // <- here
})

int keep(int x)
{
  return x;
}
