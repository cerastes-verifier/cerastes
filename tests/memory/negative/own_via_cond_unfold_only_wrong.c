// expect: error check @ L42
// mode: c23, c++20
// twin: tests/memory/own_via_cond_unfold_only.c
// Pins: 0073 item 19, 'Where': the condition that a written `CERASTES_UNFOLD` alone gives the function states no value of
// `v`: a false `check` after the two `switch`es is reported, so the condition makes nothing provable
// Pre-registered before any run (M4.8 session 1, pairs): 1 error, `check` at the marked line
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int unfold_only(struct node *o, int have, int k)
    CERASTES_REQUIRES((o == NULL || cerastes_owns_block(o)) && o != NULL)
    CERASTES_ENSURES(r, o == NULL || cerastes_owns_block(o))
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->value = 1;
  if (have) {
    n->next = NULL;
  }
  int v = 0;
  switch (k) {
  case 1:
    v = have && n->next != NULL && n->next->value > 0;
    break;
  default:
    switch ((int)(have && n->next != NULL && n->next->value > 0)) {
    case 1:
      v = 2;
    }
  }
  free(n);
  CERASTES_UNFOLD(cerastes_owns_block(o));
  o->value = 3;
  // `n->next` is null where it is set, so `v` is 0 on every path: this claims it is not
  CERASTES_CHECK(v != 0);  // <- here
  return v;
}
