// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: `push_all(struct node **a, struct node *m)`: one place instance and one plain instance; `*a` and `m` both null among the calls
// Pre-registered from record 0076 items 13 to 16 before Part N1's code; an outcome is a prediction
// two: a second instance in one contract (a commit after Part N1's first); refused until then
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

void push(struct node **n, int value)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n) && nodes_count(*n) < INT_MAX)
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n) && nodes_count(*n) == cerastes_old_value(nodes_count(*n)) + 1)
{
  struct node *m = (struct node *)malloc(sizeof(struct node));
  if (m == NULL) {
    abort();
  }
  struct node *first = *n;
  m->next = first;
  m->value = value;
  *n = m;
  CERASTES_FOLD(nodes(m));
}

void push_all(struct node **a, struct node *m)
    CERASTES_REQUIRES(cerastes_owns(*a) && nodes(*a) && nodes(m) && 0 <= nodes_count(*a) && 0 <= nodes_count(m) && nodes_count(*a) <= INT_MAX - nodes_count(m))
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
  struct holder *h = (struct holder *)malloc(sizeof(struct holder));
  struct holder *k = (struct holder *)malloc(sizeof(struct holder));
  if (h == NULL || k == NULL) {
    abort();
  }
  h->head = NULL;
  k->head = NULL;
  CERASTES_FOLD(nodes(NULL));
  CERASTES_FOLD(nodes(NULL));
  struct node *none = k->head;
  push_all(&h->head, none);
  CERASTES_FOLD(nodes(NULL));
  push(&k->head, 2);
  struct node *some = k->head;
  push_all(&h->head, some);
  struct node *x = h->head;
  nodes_dispose(x);
  free(h);
  free(k);
  return 0;
}
