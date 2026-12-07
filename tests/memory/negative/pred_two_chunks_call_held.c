// expect: error permission @ L34
// mode: c23, c++20
// twin: tests/memory/pred_two_chunks_disjunct.c
// Pins: 0071 item 13 and 0070's two-chunk limit (S58 (e)(i)): two instances held (`a`, `b`) and a call of `nodes_pass(p)` with a pointer `p` the function knows nothing about: the call's held row is the user's `permission` error, the only report under `--exhaleMode=2` (greedy Silicon added `The precondition of method ... might not hold`, `internal`); where `p` aliases `a` or `b` the callee hands the instance back, so no other error stands
// Pre-registered from record 0071 item 13 and S58 (e)(i), before any run; one error: `permission` at the call ("the call needs `nodes(p)`, which this function does not hold")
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

void nodes_pass(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(nodes(n))
{
  (void)n;
}

void call_unheld(struct node *a, struct node *b, struct node *p)
    CERASTES_REQUIRES(nodes(a) && nodes(b) && a != b)
    CERASTES_ENSURES(nodes(a) && nodes(b))
{
  (void)a;
  (void)b;
  nodes_pass(p);  // <- here
}
