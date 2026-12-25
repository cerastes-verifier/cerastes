// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a walk over a plain `cur` that pushes what it keeps on `out` by reference (`push(&out, cur->value)`): `nodes(cur) && nodes(out)`, both may be empty (one over a cell beside one over a plain holder, the counted row); the list is returned by value
// Pre-registered from record 0076 item 23 before Part B1's code; an outcome is a prediction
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

void push(struct node **n, int v)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n) && nodes_count(*n) < INT_MAX)
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n) && *n != NULL && nodes_count(*n) == cerastes_old_value(nodes_count(*n)) + 1)
{
  struct node *node = (struct node *)malloc(sizeof(struct node));
  if (node == NULL) {
    abort();
  }
  struct node *first = *n;
  node->next = first;
  node->value = v;
  CERASTES_FOLD(nodes(node));
  *n = node;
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

struct node *keep_not_20(struct node *list, int n)
    CERASTES_REQUIRES(nodes(list) && nodes_count(list) == n)
    CERASTES_ENSURES(r, nodes(r) && nodes_count(r) <= n)
{
  (void)n;
  struct node *cur = list;
  struct node *out = NULL;
  CERASTES_FOLD(nodes(out));
  [[maybe_unused]] int i = 0;
  CERASTES_INVARIANT(nodes(cur) && nodes(out) && 0 <= i && i <= n && nodes_count(cur) <= n - i && nodes_count(out) <= i)
  CERASTES_DECREASES(nodes_count(cur))
  while (cur != NULL) {
    CERASTES_UNFOLD(nodes(cur));
    struct node *next = cur->next;
    if (cur->value != 20) {
      push(&out, cur->value);
    }
    free(cur);
    cur = next;
    ++i;
  }
  CERASTES_CHECK(1 == 2);
  CERASTES_UNFOLD(nodes(cur));
  return out;
}

int main(void)
{
  struct node *head = NULL;
  CERASTES_FOLD(nodes(head));
  push(&head, 10);
  push(&head, 20);
  struct node *kept = keep_not_20(head, 2);
  nodes_dispose(kept);
  return 0;
}
