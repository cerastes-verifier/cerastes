// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0077 item 10: a `bool` member of the cursor's node as the whole condition of a kept walk (`while (c->flag)`), then a write into the node where the walk stopped
// Pre-registered from record 0077 (S14 session 2), before this test's first run; an outcome is a prediction
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  bool flag;
};

struct node *node_new(bool flag)
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = NULL;
  n->flag = flag;
  return n;
}

void nodes_dispose(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
}

void nodes_skip_flagged(struct node *n)
    CERASTES_REQUIRES(n != NULL && (n == NULL || cerastes_owns_block(n)))
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  struct node *c = n;
  CERASTES_INVARIANT((c == NULL || cerastes_owns_block(c)) && c != NULL)
  while (c->flag) {
    if (c->next == NULL) {
      break;
    }
    c = c->next;
  }
  c->flag = false;
}

int main(void)
{
  struct node *a = node_new(true);
  nodes_skip_flagged(a);
  nodes_dispose(a);
  return 0;
}
