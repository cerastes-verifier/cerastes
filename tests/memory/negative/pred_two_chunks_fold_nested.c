// expect: error lifetime @ L32
// expect: error permission @ L34
// mode: c23, c++20
// twin: tests/memory/pred_two_chunks_disjunct.c
// Pins: 0071 item 13 and 0070's two-chunk limit (S58 (e)(i)): two instances held (`a`, `b`) and a written `fold` of a node whose `next` is a pointer `p` the function knows nothing about: the nested instance's held row is the user's `permission` error, with no `internal` entry under `--exhaleMode=2` (greedy Silicon added `Folding nodes(m) might fail`, `internal`); where `p` aliases `a` or `b` the `unfold` right after gives the instance back, so no other error stands. Storing `p` is a use of an unheld pointer: on the path where `p` is non-null and aliases nothing its liveness row fails first (`lifetime`, the 0028 item 3a row, genuine); the held row of the nested instance is the report of the path where `p` is null (a null pointer is no instance unless folded)
// Pre-registered from record 0071 item 13 and S58 (e)(i), before any run; two errors, no `internal`: `lifetime` at the store `m->next = p` (the use of `p`, path `p` non-null) and `permission` at the `fold` ("folds `nodes(m)` without holding `nodes(m->next)`", path `p` null)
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

void fold_unheld(struct node *a, struct node *b, struct node *p)
    CERASTES_REQUIRES(nodes(a) && nodes(b) && a != b)
    CERASTES_ENSURES(nodes(a) && nodes(b))
{
  (void)a;
  (void)b;
  struct node *m = (struct node *)malloc(sizeof(struct node));
  if (m == NULL) {
    abort();
  }
  m->next = p;  // <- here
  m->value = 0;
  CERASTES_FOLD(nodes(m));  // <- here
  CERASTES_UNFOLD(nodes(m));
  free(m);
}
