// expect: error permission @ L88
// mode: c23, c++20
// twin: tests/memory/pred_rec_nodes_forms.c
// Pins: 0070 item 4 (the call's liveness row, non-null side)
// Pre-registered from record 0070 items 4 and 5, before any run (question-160 correction after the first run: `keep(p)` with `requires cerastes_live(p)` on a pointer whose object is folded is itself the listed false alarm, so the liveness cell is now given away on a local node, before its fold, as pred_call_liveness_not_whole.c does); one error: `permission` at `nodes_pass(n)` in the added function `nodes_pass_after_keep`: `n` is non-null and `keep(n)` kept a fraction of its liveness cell, so the whole cell the call needs is not held (the null call just before it, `nodes_pass(a)`, holds: the row is guarded)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}

struct node *nodes_nil(void)
    CERASTES_ENSURES(r, nodes(r) && r == NULL)
{
  CERASTES_FOLD(nodes(NULL));
  return NULL;
}

struct node *nodes_cons(struct node *rest, int value)
    CERASTES_REQUIRES(nodes(rest))
    CERASTES_ENSURES(r, nodes(r) && r != NULL)
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = rest;
  n->value = value;
  CERASTES_FOLD(nodes(n));
  return n;
}

struct node *nodes_tail(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, nodes(r))
{
  CERASTES_UNFOLD(nodes(n));
  if (n == NULL) {
    CERASTES_FOLD(nodes(n));
    return n;
  }
  struct node *next = n->next;
  free(n);
  return next;
}

void nodes_pass(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(nodes(n))
{
  (void)n;
}

void nodes_discard_nil(void)
{
  struct node *n = nodes_nil();
  CERASTES_UNFOLD(nodes(n));
  (void)n;
}

void keep(struct node *p)
    CERASTES_REQUIRES(cerastes_live(p))
{
  (void)p;
}

void nodes_pass_after_keep(void)
{
  struct node *z = NULL;
  CERASTES_FOLD(nodes(z));
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = z;
  n->value = 0;
  keep(n);
  CERASTES_FOLD(nodes(n));
  nodes_pass(n);  // <- here
}

struct node *nodes_demo(void)
    CERASTES_ENSURES(r, nodes(r))
{
  struct node *a = nodes_nil();
  nodes_pass(a);
  struct node *b = nodes_cons(a, 1);
  nodes_pass(b);
  struct node *c = nodes_cons(b, 2);
  struct node *d = nodes_tail(c);
  return d;
}
