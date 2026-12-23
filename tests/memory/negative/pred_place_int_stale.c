// expect: error permission @ L80
// mode: c23, c++20
// twin: tests/memory/pred_place_int.c
// Pins: the object the cell points to is inside the instance after the call
// From Audit N's probe n04 (auditor-report-6.md), written after Part N1's code (test-mutator-e); not pre-registered
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

struct holder {
  struct node *head;
  int tag;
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

void nodes_dispose(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_DECREASES(nodes_count(n))
{
  CERASTES_UNFOLD(nodes(n));
  if (n != NULL) {
    struct node *next = n->next;
    free(n);
    nodes_dispose(next);
  }
}

CERASTES_PREDICATE bool icell(int *p)
{
  return cerastes_owns_block(p);
}

struct ih {
  int *slot;
};

void touch(int **n)
    CERASTES_REQUIRES(cerastes_owns(*n) && icell(*n))
    CERASTES_ENSURES(cerastes_owns(*n) && icell(*n))
{
  int *p = *n;
  CERASTES_UNFOLD(icell(p));
  *p = 4;
  CERASTES_FOLD(icell(p));
}

int main(void)
{
  struct ih *h = (struct ih *)malloc(sizeof(struct ih));
  if (h == NULL) {
    abort();
  }
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    abort();
  }
  *p = 1;
  CERASTES_FOLD(icell(p));
  h->slot = p;
  touch(&h->slot);
  CERASTES_CHECK(*p == 1);  // @here
  int *q = h->slot;
  CERASTES_UNFOLD(icell(q));
  free(q);
  free(h);
  return 0;
}
