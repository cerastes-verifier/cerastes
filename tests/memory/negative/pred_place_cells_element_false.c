// expect: error check @ L82
// mode: c23, c++20
// twin: tests/memory/pred_place_cells.c
// Pins: vacuity: the state after a call whose cell is an array element is feasible
// From Audit N's probe a22 (auditor-report-6.md), written after Part N1's code (test-mutator-e); not pre-registered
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

void init_empty(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n))
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n) && nodes_count(*n) == 0)
{
  *n = NULL;
  CERASTES_FOLD(nodes(NULL));
}

void keep(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n))
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n))
{
  (void)n;
}

struct node *g_head;

void in_global(void)
    CERASTES_REQUIRES(cerastes_owns(g_head))
    CERASTES_ENSURES(cerastes_owns(g_head))
{
  g_head = NULL;
  CERASTES_FOLD(nodes(NULL));
  struct node **pp = &g_head;
  keep(pp);
  struct node *last = g_head;
  nodes_dispose(last);
}

void in_element(void)
{
  struct node *arr[2] = {NULL, NULL};
  CERASTES_FOLD(nodes(NULL));
  struct node **pp = &arr[1];
  keep(pp);
  CERASTES_CHECK(1 == 0);  // @here
  struct node *last = arr[1];
  nodes_dispose(last);
}

void in_heap_cell(void)
{
  struct node **pp = (struct node **)malloc(sizeof(struct node *));
  if (pp == NULL) {
    abort();
  }
  *pp = NULL;
  CERASTES_FOLD(nodes(NULL));
  keep(pp);
  struct node *last = *pp;
  nodes_dispose(last);
  free(pp);
}

void in_fresh_node(void)
{
  struct node *m = (struct node *)malloc(sizeof(struct node));
  if (m == NULL) {
    abort();
  }
  m->value = 1;
  m->next = NULL;
  init_empty(&m->next);
  CERASTES_FOLD(nodes(m));
  nodes_dispose(m);
}
