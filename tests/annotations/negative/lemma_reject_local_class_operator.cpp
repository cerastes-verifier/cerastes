// expect: rejected cerastes-ghost @ L13
// expect: native-ok
// mode: c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16: a local class with an operator function in a lemma's body (record 0074 item 14 (xii): with no spec-only operator, real code's operator lookup never meets one; a local class in a lemma is refused by the reader)
// Pre-registered from record 0074 (Part L), before any run: one rejection `cerastes-ghost` at the marked line (a local class with an operator function in a lemma's body (record 0074 item 14 (xii): with no spec-only operator, real code's operator lookup never meets one; a local class in a lemma is refused by the reader)). UNSURE: the line (the declaration statement's) and the tag: EDG's own `spec_only_operator` may refuse the operator first (the fork refuses a spec-only operator function), then the tag changes and the line moves to the operator's. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void lem(int x)
    CERASTES_REQUIRES(0 <= x && x < 1000)
{
  struct acc {  // <- here
    int v;
    int operator+(int w) const { return v + w; }
  };
})

int keep(int x)
{
  return x;
}
