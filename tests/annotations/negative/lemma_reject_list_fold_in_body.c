// expect: rejected cerastes-ghost @ L18
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16 (f): a `fold` of the list instance cerastes writes (`cerastes_owns_block(n)` over an owning-field node) in a lemma's body (the edg-backend's B10; M8)
// Pre-registered from record 0074 item 16 (session 4, settled before Part L's code), before any run: one rejection `cerastes-ghost` at the marked line (a `fold` of the list instance cerastes writes (`cerastes_owns_block(n)` over an owning-field node) in a lemma's body (the edg-backend's B10; M8)). UNSURE: the line (the statement's) and that the reader refuses before the fold's own rows (the lemma holds no instance, so the fold would fail its permission row if it were read). the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

CERASTES_LEMMA(void fold_list(struct node *n)
    CERASTES_REQUIRES(0 == 0)
{
  CERASTES_FOLD(cerastes_owns_block(n));  // <- here
})

int keep(int x)
{
  return x;
}
