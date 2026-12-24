// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 17, the opener by a call's result: two nodes from a constructor, linked and returned; `b` is never dereferenced, so it is counted only as a result of `node_new`
// Pre-registered from record 0073 item 17 (S13), before any run; verifies in both modes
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
  a->next = b;
  return a;
}
