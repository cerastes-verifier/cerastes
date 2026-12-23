// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: item 14: a loop that carries the cell (with and without it in the invariant) while the instance stays in the frame; a parameter assigned (`n = &m->next`) after an unfold that is folded again, the `ensures` naming the entry cell; a liveness cell lent after `unfold`
// Written after Part N1's code (test-mutator-e); the verdict is the rule's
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

int peek(int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(cerastes_reads(*p))
{
  return *p;
}

void idle(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n))
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n) && nodes_count(*n) == cerastes_old_value(nodes_count(*n)))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
  (void)n;
}

void carried(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n))
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n) && nodes_count(*n) == cerastes_old_value(nodes_count(*n)))
{
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*n) && 0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
  (void)n;
}

void assigned(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n))
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n) && nodes_count(*n) == cerastes_old_value(nodes_count(*n)))
{
  struct node *m = *n;
  if (m != NULL) {
    CERASTES_UNFOLD(nodes(m));
    n = &m->next;
    CERASTES_FOLD(nodes(m));
  }
  (void)n;
}

void lends(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n))
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n) && nodes_count(*n) == cerastes_old_value(nodes_count(*n)))
{
  struct node *m = *n;
  if (m != NULL) {
    CERASTES_UNFOLD(nodes(m));
    int v = peek(&m->value);
    (void)v;
    CERASTES_FOLD(nodes(m));
  }
}

int main(void)
{
  struct holder *h = (struct holder *)malloc(sizeof(struct holder));
  if (h == NULL) {
    abort();
  }
  h->head = NULL;
  h->tag = 7;
  CERASTES_FOLD(nodes(NULL));
  idle(&h->head);
  carried(&h->head);
  assigned(&h->head);
  lends(&h->head);
  struct node *last = h->head;
  nodes_dispose(last);
  free(h);
  return 0;
}
