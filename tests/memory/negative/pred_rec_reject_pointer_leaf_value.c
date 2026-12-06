// expect: rejected cerastes-unsupported_annotation @ L25
// expect: rejected cerastes-unsupported_annotation @ L34
// expect: rejected cerastes-unsupported_annotation @ L43
// expect: rejected cerastes-unsupported_annotation @ L53
// expect: rejected cerastes-unsupported_annotation @ L59
// mode: c23, c++20
// twin: tests/memory/pred_rec_nodes_forms.c
// Pins: 0070 item 8 (home M8: a pointer leaf read as a value): `cerastes_unfolding(one(n), n->next == NULL)` and its variants in an `ensures` (direct form) and in a getter that returns it (int and bool), `one` a 0069-shape predicate over a structure with a link; the read is refused at its line
// Pre-registered from audit A (probes ptrleaf1/2/4, plainlink), before the fix lands; five rejections; the tag `unsupported_annotation` is confirmed: the tool prints it at each read after edg-backend's fix (first run, report 7)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool one(struct node *n)
{
  return cerastes_owns_block(n);
}

void direct_null(struct node *n)
    CERASTES_REQUIRES(one(n))
    CERASTES_ENSURES(one(n) && cerastes_unfolding(one(n), n->next == NULL))  // <- here
{
  CERASTES_UNFOLD(one(n));
  n->next = NULL;
  CERASTES_FOLD(one(n));
}

void direct_self(struct node *n)
    CERASTES_REQUIRES(one(n))
    CERASTES_ENSURES(one(n) && cerastes_unfolding(one(n), n->next == n))  // <- here
{
  CERASTES_UNFOLD(one(n));
  n->next = n;
  CERASTES_FOLD(one(n));
}

void direct_not_null(struct node *n)
    CERASTES_REQUIRES(one(n))
    CERASTES_ENSURES(one(n) && cerastes_unfolding(one(n), n->next != NULL))  // <- here
{
  CERASTES_UNFOLD(one(n));
  n->next = n;
  CERASTES_FOLD(one(n));
}

CERASTES_PURE int one_is_last(struct node *n)
    CERASTES_REQUIRES(one(n))
{
  return cerastes_unfolding(one(n), n->next == NULL);  // <- here
}

CERASTES_PURE bool one_is_last_bool(struct node *n)
    CERASTES_REQUIRES(one(n))
{
  return cerastes_unfolding(one(n), n->next == NULL);  // <- here
}
