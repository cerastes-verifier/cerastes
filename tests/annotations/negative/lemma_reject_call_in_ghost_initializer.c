// expect: rejected cerastes-ghost @ L18
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16: a lemma call as an expression (a ghost local's initializer): the call stands only as a statement of its own
// Pre-registered from record 0074 (Part L), before any run: one rejection `cerastes-ghost` at the marked line (a lemma call as an expression (a ghost local's initializer): the call stands only as a statement of its own). UNSURE: the tag (`cerastes-ghost`; or `annotation_side_effect`/`unsupported_annotation_expression` as for Part G's `ghost_reject_init_call.c`). the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void lem(int x)
    CERASTES_REQUIRES(0 <= x)
{
})

int use(int x)
    CERASTES_REQUIRES(0 <= x)
{
  CERASTES_GHOST(int g = (lem(x), 0));  // <- here
  return x;
}
