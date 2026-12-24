// expect: error permission @ L89
// mode: c23, c++20
// twin: tests/memory/pred_pair_push_all.c
// Pins: record 0076 item 22: the list that `*a` holds passed as the parameter too: held once, needed twice
// Pre-registered from record 0076 item 22 and Part L's build reports, before any verifier run of it (the encoder alone had read it); the program was corrected after its first run (question 160), its expectation unchanged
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

struct node *nodes_cons(struct node *rest, int value)
    CERASTES_REQUIRES(nodes(rest) && nodes_count(rest) < INT_MAX)
    CERASTES_ENSURES(r, nodes(r) && r != NULL && nodes_count(r) == cerastes_old_value(nodes_count(rest)) + 1)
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


void push_all(struct node **a, struct node *m)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && nodes(m) && 0 <= nodes_count(*a) && 0 <= nodes_count(m) && nodes_count(m) <= 1000 && nodes_count(*a) <= 2000 - nodes_count(m))
    CERASTES_ENSURES(cerastes_owns(*a) && nodes(*a) && nodes_count(*a) == cerastes_old_value(nodes_count(*a)) + cerastes_old_value(nodes_count(m)))
    CERASTES_DECREASES(nodes_count(m))
{
  CERASTES_UNFOLD(nodes(m));
  if (m != NULL) {
    struct node *rest = m->next;
    struct node *first = *a;
    m->next = first;
    *a = m;
    CERASTES_FOLD(nodes(m));
    push_all(a, rest);
  }
}

int main(void)
{
  struct node *head = NULL;
  CERASTES_FOLD(nodes(head));
  struct node *m = NULL;
  CERASTES_FOLD(nodes(m));
  push_all(&head, m);
  struct node *e = NULL;
  CERASTES_FOLD(nodes(e));
  struct node *two = nodes_cons(e, 2);
  push_all(&head, two);
  struct node *f = NULL;
  CERASTES_FOLD(nodes(f));
  struct node *three = nodes_cons(f, 3);
  push_all(&head, three);
  struct node *again = head;
  push_all(&head, again);  // <- here
  nodes_dispose(head);
  return 0;
}
