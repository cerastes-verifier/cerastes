// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: `goto` over `unfold`/`fold` of `head` and over `return drop_first(head);`, and an unbraced `case` after a `fold` or an `unfold`, in a function that takes `&head`
// Written for record 0076 item 17 after Part N2's code, from Audit X2's probes: these jumps were refused as jumps past a declaration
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
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n))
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

struct node *drop_first(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, nodes(r))
{
  CERASTES_UNFOLD(nodes(n));
  if (n == NULL) {
    CERASTES_FOLD(nodes(NULL));
    return NULL;
  }
  struct node *next = n->next;
  free(n);
  return next;
}

void goto_over_fold(int c)
{
  struct node *head = NULL;
  CERASTES_FOLD(nodes(head));
  push(&head, 1);
  if (c) {
    goto done;
  }
  CERASTES_UNFOLD(nodes(head));
  CERASTES_FOLD(nodes(head));
done:
  dispose_ref(&head);
}

struct node *goto_over_return(int c)
    CERASTES_ENSURES(r, nodes(r))
{
  struct node *head = NULL;
  CERASTES_FOLD(nodes(head));
  push(&head, 1);
  if (c) {
    goto done;
  }
  return drop_first(head);
done:
  return head;
}

void case_after_fold(int c)
{
  struct node *head = NULL;
  CERASTES_FOLD(nodes(head));
  push(&head, 1);
  switch (c) {
  case 1:
    CERASTES_UNFOLD(nodes(head));
    CERASTES_FOLD(nodes(head));
    break;
  default:
    break;
  }
  dispose_ref(&head);
}

void case_after_unfold(int c)
{
  struct node *head = NULL;
  CERASTES_FOLD(nodes(head));
  push(&head, 1);
  switch (c) {
  case 1:
    CERASTES_UNFOLD(nodes(head));
    break;
  default:
    CERASTES_UNFOLD(nodes(head));
    break;
  }
  CERASTES_FOLD(nodes(head));
  dispose_ref(&head);
}
