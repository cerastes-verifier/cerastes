// expect: error leak @ L65
// mode: c23, c++20
// twin: tests/memory/pred_seq_pair_two_nulls.c
// Pins: 0074 item 10 as amended, the DISTINCT case of the back edge's leak bound `perm(nodes(x)) <= ((a == b) ? 2 * write : write)`: `b` is non-null, `a` is null (the pair row holds, `a != b`), and the body folds a second null instance that the invariant does not carry: `a` holds two units where the bound allows one (`write`); one error, `leak` at the body's closing brace; weakening the bound `write` to `2 * write` would let it verify (the boundary check of report 10); the mirror of pred_seq_pair_distinct_stray_null.c (the leak row of the FIRST instance, `perm(nodes(a)) <= ...`, is the one exercised here); the equal case is pred_seq_pair_third_null_carried.c
// Pre-registered from record 0074 item 10 as amended, before any run (test-mutator report 10): one error: `leak` at the closing brace of the loop body; UNSURE: nothing else fails (the unfold after the loop consumes the one unit of `a` the invariant names, the other would already have failed)
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PURE int nodes_count(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, 0 <= r && r <= INT_MAX)
    CERASTES_DECREASES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : 1 + nodes_count(n->next));
}

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && nodes_count(n->next) < INT_MAX);
}

struct node *nodes_nil(void)
    CERASTES_ENSURES(r, nodes(r) && r == NULL)
{
  CERASTES_FOLD(nodes(NULL));
  return NULL;
}

struct node *nodes_cons(struct node *rest, int value)
    CERASTES_REQUIRES(nodes(rest) && nodes_count(rest) < INT_MAX)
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

void spin_distinct_first(struct node *b, int k)
    CERASTES_REQUIRES(nodes(b) && b != NULL && 0 <= k)
    CERASTES_ENSURES(nodes(b))
{
  struct node *a = nodes_nil();
  if (a != NULL) {
    abort();
  }
  int i = 0;
  CERASTES_INVARIANT(nodes(a) && nodes(b) && 0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    CERASTES_FOLD(nodes(NULL));
    i++;
  }
  CERASTES_UNFOLD(nodes(a));
}
