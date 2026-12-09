// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 1 (a payload is a structure that is not a node, has no owning or marked member and a block site can cover: plain NON-owning pointer members qualify; Audit PL note 7): `struct rec` has two plain pointer members (`struct node *a`, `struct rec *b`) and an `int`; `node_push` writes all three and the fold runs the payload's rows over each cell (a pointer cell's value and flag included); `node_drop` frees the record and the node by recursion
// Pre-registered from record 0073 item 1 and Audit PL note 7 (the auditor's shallow.c: built by p1, lints clean, verifies), before any run, before any run; verifies in both modes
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
  p->b = NULL;
  p->id = 1;
  n->next = rest;
  n->pay = p;
  return n;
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
