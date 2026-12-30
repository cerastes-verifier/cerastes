// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: `push` on a by-reference list in the outer loop, with a chain read and a `break` in an inner loop over an `owning` list: two features of the list rules in one loop
// Pre-registered (M4.8 session 1, pairs) from the frozen base's outcome of the probe b1_brk_ok.c of Audit J of M4.7 session 7, before this file's first run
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
void dispose_ref(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n))
    CERASTES_ENSURES(cerastes_owns(*n) && *n == NULL)
{
  struct node *first = *n;
  nodes_dispose(first);
  *n = NULL;
}
struct on {
  CERASTES_OWNING struct on *next;
  int value;
};
void on_free(struct on *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct on *next = n->next;
    free(n);
    n = next;
  }
}
struct on *on_new(int v, struct on *next)
    CERASTES_REQUIRES(next == NULL || cerastes_owns_block(next))
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  struct on *n = (struct on *)malloc(sizeof(struct on));
  if (n == NULL) {
    abort();
  }
  n->next = next;
  n->value = v;
  return n;
}
struct on *mk3(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  struct on *c1 = on_new(1, NULL);
  struct on *c2 = on_new(2, c1);
  return on_new(3, c2);
}
int f(int n)
    CERASTES_REQUIRES(0 <= n && n < 100)
{
  struct node *head = NULL;
  CERASTES_FOLD(nodes(head));
  int i = 0;
  CERASTES_INVARIANT(nodes(head) && 0 <= i && i <= n && nodes_count(head) == i)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    struct on *b = mk3();
    int c = 0;
    CERASTES_INVARIANT((b == NULL || cerastes_owns_block(b)) && 0 <= c && c <= 1)
    while (b != NULL) {
      if (b->next != NULL && b->next->value == i) {
        c = 1;
        break;
      }
      struct on *next = b->next;
      free(b);
      b = next;
    }
    on_free(b);
    push(&head, c);
    ++i;
  }
  dispose_ref(&head);
  return 0;
}
int main(void)
{
  return f(3);
}
