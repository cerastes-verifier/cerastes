// expect: error termination @ L68
// mode: c23, c++20
// twin: tests/memory/list_push_pop_length.c
// Pins: 0070 item 12 (a getter application as a function's measure): `list_length` recurses on `n` itself, whose instance is still held (the unfold, the local `next` and the fold are gone, and `result = rest;` keeps the `ensures` provable from the callee's), so the callee's measure `nodes_count(n)` equals the caller's; one error, `termination` at the recursive call
// Pre-registered from record 0070 item 12, before any run; one error: `termination` at the recursive call (UNSURE: that no second error follows: `result = 1 + rest` cannot overflow only if `rest < INT_MAX`, which no clause gives here, so an `overflow` at the `+` is possible: if the first run reports it, the twin's `result = 1 + rest` becomes `result = rest`)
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
  if (n != NULL) {
    int rest = list_length(n);  // <- here
    result = rest;
  }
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
