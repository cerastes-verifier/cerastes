// expect: rejected cerastes-unsupported_annotation @ L26
// mode: c23, c++20
// twin: tests/memory/own_list_unfold_written.c
// Pins: 0071 item 9 (home M8): a written `CERASTES_FOLD(cerastes_owns_block(p))` over a pointer to a structure that is not a list node (no owning member): `unsupported_annotation` at the `fold`
// Pre-registered from record 0071 item 9, before any run; one rejection at the `fold`
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

struct plain {
  int x;
};

void fold_plain(struct plain *p)
    CERASTES_REQUIRES(cerastes_owns_block(p))
    CERASTES_ENSURES(cerastes_owns_block(p))
{
  CERASTES_FOLD(cerastes_owns_block(p));  // <- here
}
