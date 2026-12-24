// expect: error leak @ L35
// mode: c23, c++20
// twin: tests/memory/own_deep_two_new.c
// Pins: a third node from the constructor that nothing links: `leak` (the nested fold takes only the nodes below the one handed over)
// Pre-registered from record 0073 item 17 (S13), before any run; 1 error(s): `leak` at the marked line
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct node *node_new(int v)
    CERASTES_ENSURES(r, cerastes_owns_block(r) && r->next == NULL)
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = NULL;
  n->value = v;
  return n;
}

struct node *two(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  struct node *a = node_new(1);
  struct node *b = node_new(2);
  struct node *c = node_new(3);
  a->next = b;
  c->next = NULL;
  return a;
}  // <- here
