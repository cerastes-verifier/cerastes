// expect: error uninitialized @ L38
// mode: c23, c++20
// twin: tests/memory/own_payload_plain_pointers.c
// Pins: 0073 items 1 and 8 (every cell of the payload has a value, a plain pointer member's included; Audit PL note 7): `p->b` is never written: the fold on demand at the `return` reports that cell's flag row: one `uninitialized` at the `return`
// Pre-registered from record 0073 item 8 and Audit PL note 7, one error at the `return` (UNSURE: that no second error follows: the pointer cell is not a link), before any run
#include <cerastes.h>
#include <stdlib.h>

struct node;

struct rec {
  struct node *a;
  struct rec *b;
  int id;
};

struct node {
  CERASTES_OWNING struct node *next;
  CERASTES_OWNING struct rec *pay;
};

struct node *node_push(struct node *rest)
    CERASTES_REQUIRES(rest == NULL || cerastes_owns_block(rest))
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  struct rec *p = (struct rec *)malloc(sizeof(struct rec));
  if (p == NULL) {
    abort();
  }
  p->a = NULL;
  p->id = 1;
  n->next = rest;
  n->pay = p;
  return n;  // <- here
}

void node_drop(struct node *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
{
  if (t != NULL) {
    struct rec *r = t->pay;
    free(r);
    node_drop(t->next);
    free(t);
  }
}
