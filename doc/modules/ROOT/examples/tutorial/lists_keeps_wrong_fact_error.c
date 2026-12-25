// expect: error invariant-entry @ L61
// expect: error postcondition @ L67
// mode: c23, c++20
// The second condition of the clause is one off: it does not hold where the loop begins.
// Derived from lists_keeps.c.
// tag::source[]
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

struct node *list_new(void)
    CERASTES_ENSURES(r, nodes(r) && nodes_count(r) == 0)
{
  CERASTES_FOLD(nodes(NULL));
  return NULL;
}

struct node *list_push(struct node *n, int value)
    CERASTES_REQUIRES(nodes(n) && nodes_count(n) < INT_MAX)
    CERASTES_ENSURES(r, nodes(r) && nodes_count(r) == cerastes_old_value(nodes_count(n)) + 1)
{
  struct node *m = (struct node *)malloc(sizeof(struct node));
  if (m == NULL) {
    abort();
  }
  m->next = n;
  m->value = value;
  CERASTES_FOLD(nodes(m));
  return m;
}

// tag::count[]
int list_length(struct node *list)
    CERASTES_REQUIRES(nodes(list))
    CERASTES_ENSURES(r, nodes(list) && nodes_count(list) == cerastes_old_value(nodes_count(list)) && r == nodes_count(list))
{
  struct node *n = list;
  int i = 0;
  CERASTES_INVARIANT(nodes(n) && 0 <= i && i <= INT_MAX - nodes_count(n) && i + nodes_count(n) == cerastes_old_value(nodes_count(list)))
  CERASTES_DECREASES(nodes_count(n))
  CERASTES_KEEPS(nodes_count(n) <= INT_MAX - i, cerastes_whole(nodes_count(n)) == i + nodes_count(n) - 1)
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    n = n->next;
    i++;
  }
  return i;
}
// end::count[]

void list_dispose(struct node *n)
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

int main(void)
{
  struct node *l0 = list_new();
  struct node *l1 = list_push(l0, 10);
  struct node *l2 = list_push(l1, 20);
  int length = list_length(l2);
  CERASTES_CHECK(length == 2);
  (void)length;
  list_dispose(l2);
  return 0;
}
// end::source[]
