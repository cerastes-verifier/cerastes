// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: M4's acceptance (the linked-list pair of the roadmap): a singly linked list of `int` over the recursive predicate `nodes(n)` (nullable, a value clause bounding the count) and the getter `nodes_count`; `list_push`, `list_pop` (a non-empty list), the recursive C function `list_length` that returns `nodes_count(n)` (its `ensures`) with the measure `nodes_count(n)`, a recursive `list_free`, and a `main` that pushes three, measures, pops, measures and frees everything
// Pre-registered from record 0070 items 1, 3 to 8 and 12 and the plan's section 6 Part F, before any run; verifies in both modes (the forms are those of `pred_rec_get_nodes.c` and Part E's `sum.c`: `list_length` is `nodes_get_sum` over `int`, its call stands alone: `int rest = list_length(next); result = 1 + rest;`, since a call of an instance-holding function inside an expression is refused). UNSURE: that `main`'s checks `len == 3` and `len2 == 2` follow from the `ensures` of push, length and pop (the counts chain through three pushes)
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

struct node *list_pop(struct node *n)
    CERASTES_REQUIRES(nodes(n) && 0 < nodes_count(n))
    CERASTES_ENSURES(r, nodes(r) && nodes_count(r) == cerastes_old_value(nodes_count(n)) - 1)
{
  CERASTES_UNFOLD(nodes(n));
  struct node *next = n->next;
  free(n);
  return next;
}

int list_length(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, nodes(n) && nodes_count(n) == cerastes_old_value(nodes_count(n)) && r == nodes_count(n))
    CERASTES_DECREASES(nodes_count(n))
{
  int result = 0;
  CERASTES_UNFOLD(nodes(n));
  if (n != NULL) {
    struct node *next = n->next;
    int rest = list_length(next);
    result = 1 + rest;
  }
  CERASTES_FOLD(nodes(n));
  return result;
}

void list_free(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_DECREASES(nodes_count(n))
{
  CERASTES_UNFOLD(nodes(n));
  if (n != NULL) {
    struct node *next = n->next;
    free(n);
    list_free(next);
  }
}

int main(void)
{
  struct node *l0 = list_new();
  struct node *l1 = list_push(l0, 10);
  struct node *l2 = list_push(l1, 20);
  struct node *l3 = list_push(l2, 30);
  int len = list_length(l3);
  CERASTES_CHECK(len == 3);
  struct node *l4 = list_pop(l3);
  int len2 = list_length(l4);
  CERASTES_CHECK(len2 == 2);
  list_free(l4);
  (void)len;
  (void)len2;
  return 0;
}
