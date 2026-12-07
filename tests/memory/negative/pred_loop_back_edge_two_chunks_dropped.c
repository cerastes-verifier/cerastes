// expect: error permission @ L75
// mode: c23, c++20
// twin: tests/memory/pred_loop_pair.c
// Pins: 0070 item 10 (the back-edge row, with TWO instances in the invariant): the invariant holds `nodes(a)` and `nodes(b)`, the body frees the list `b`; at the back edge `nodes(a)` is held and `nodes(b)` is not, so exactly one error, `permission` at the loop body's closing brace, and nothing else (the `ensures nodes(a) && nodes(b)` holds at the loop's exit, so no `leak` at the function's end). It does NOT pin the audit's ending-assert design, which was reverted (a path that survives a failed unit row with two chunks held assumes a disjunction Silicon cannot use); the two-chunk `internal` report that record 0070 listed (a held chunk next to a missing one at the ENTRY row, which exited 3) is gone since Part T of M4.5f4 (record 0071 item 13: Silicon is started with `--exhaleMode=2` for a Viper file that declares a predicate); tests/memory/pred_two_chunks_disjunct.c and tests/memory/negative/pred_two_chunks_{loop_entry,call_held,fold_nested}.c now test those shapes
// Pre-registered from record 0070 item 10, before any run; exactly one error: `permission` at the loop body's closing brace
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

void nodes_free_all(struct node *n)
    CERASTES_REQUIRES(nodes(n))
{
  CERASTES_INVARIANT(nodes(n))
  CERASTES_DECREASES(nodes_count(n))
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    struct node *next = n->next;
    free(n);
    n = next;
  }
  CERASTES_UNFOLD(nodes(n));
}

void g(struct node *a, struct node *b, int k)
    CERASTES_REQUIRES(nodes(a) && nodes(b) && a != b && 0 <= k)
    CERASTES_ENSURES(nodes(a) && nodes(b))
{
  int i = 0;
  CERASTES_INVARIANT(nodes(a) && nodes(b) && 0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    nodes_free_all(b);
    i++;
  }  // <- here
}
