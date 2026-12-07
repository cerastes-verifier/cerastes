// expect: error leak @ L103
// mode: c23, c++20
// twin: tests/memory/list_push_pop_length.c
// Pins: 0070 item 7 and 0047 item 7: `main` measures and pops but never frees the list: the two nodes and their instance are still held when `main` returns; one error, `leak` at the closing brace of `main`
// Pre-registered from record 0070 items 7 and 11, before any run; one error: `leak` at the closing brace of `main` (UNSURE: that the line is the brace and not the `return`, as `pred_leak_main.c`)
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
  (void)len;
  (void)len2;
  return 0;
}  // <- here
