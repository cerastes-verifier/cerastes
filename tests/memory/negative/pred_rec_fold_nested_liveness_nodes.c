// expect: error permission @ L66
// mode: c23, c++20
// twin: tests/memory/pred_rec_nodes_forms.c
// Pins: 0070 item 6 (the nested instance's liveness row of `fold nodes(n)`, guarded by `rest != null ==>` for a nullable nested predicate; the null side is vacuous: `nodes_cons(nodes_nil(), 1)` in the positive)
// Pre-registered from record 0070 item 6, before any run (question-160 correction after the first run: `keep(p)` with `requires cerastes_live(p)` on a pointer whose object is folded is itself the listed false alarm, so the liveness cell is now given away on a local node, before its fold, as pred_call_liveness_not_whole.c does); one error: `permission` at `fold nodes(b)` in the added function `nodes_cons_after_keep`: `keep(a)` kept a fraction of `a`'s liveness cell before its own fold, so the nested unit's liveness (`b->next == a`) is not whole; the nested instance is held (a nullable one needs no non-null row)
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

void keep(struct node *p)
    CERASTES_REQUIRES(cerastes_live(p))
{
  (void)p;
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

void nodes_cons_after_keep(void)
{
  struct node *z = NULL;
  CERASTES_FOLD(nodes(z));
  struct node *a = (struct node *)malloc(sizeof(struct node));
  if (a == NULL) {
    abort();
  }
  a->next = z;
  a->value = 0;
  keep(a);
  CERASTES_FOLD(nodes(a));
  struct node *b = (struct node *)malloc(sizeof(struct node));
  if (b == NULL) {
    abort();
  }
  b->next = a;
  b->value = 1;
  CERASTES_FOLD(nodes(b));  // <- here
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
