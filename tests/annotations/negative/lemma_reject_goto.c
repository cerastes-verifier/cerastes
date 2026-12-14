// expect: rejected cerastes-ghost @ L14
// expect: rejected cerastes-ghost @ L15
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16: a `goto` in a lemma (the jump and its label: a goto needs a label to compile, and the label is refused on its own: two lines for the one construct)
// Pre-registered from record 0074 (Part L), before any run: one rejection `cerastes-ghost` at the marked lines (a `goto` in a lemma (the jump and its label: a goto needs a label to compile, and the label is refused on its own: two lines for the one construct)). UNSURE: none: the edg-backend-l3 probe printed `ghost` at the goto and at the label (a label is refused on its own); `lemma_reject_label.c` pins the label alone. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void lem(int x)
    CERASTES_REQUIRES(0 <= x && x < 1000)
{
  goto done;  // <- here
  done:;  // <- here2
})

int keep(int x)
{
  return x;
}
