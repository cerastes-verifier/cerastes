// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: an `owning` list opened two nodes deep in a loop that returns, beside a by-reference list that the loop's `requires` frames (`cerastes_owns(*n) && nodes(*n)`): S13's nested fold beside a framed cell
// Pre-registered (M4.8 session 1, pairs) from the frozen base's outcome of the probe a3_ret_ok.c of Audit J of M4.7 session 7, before this file's first run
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
int g(struct node **n, int key, int rounds)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n) && nodes_count(*n) < 1000 && 0 <= rounds)
    CERASTES_ENSURES(r, cerastes_owns(*n) && nodes(*n) && nodes_count(*n) <= cerastes_old_value(nodes_count(*n)) + 2)
{
  struct on *o = mk3();
  push(n, 7);
  int i = 0;
  CERASTES_INVARIANT(o == NULL || cerastes_owns_block(o))
  CERASTES_INVARIANT(0 <= i && i <= rounds)
  CERASTES_DECREASES(rounds - i)
  while (i < rounds) {
    if (o != NULL) {
      struct on *m = o->next;
      if (m != NULL && m->next != NULL) {
        if (m->next->value == key) {
          on_free(o);
          return 1;
        }
      }
    }
    i++;
  }
  push(n, 8);
  on_free(o);
  return 0;
}
int main(void)
{
  struct node *head = NULL;
  CERASTES_FOLD(nodes(head));
  int r = g(&head, 1, 3);
  dispose_ref(&head);
  return r == 1 ? 0 : 1;
}
