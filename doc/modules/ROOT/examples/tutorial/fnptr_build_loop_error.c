// expect: error precondition @ L93
// mode: c23, c++20
// The loop invariant does not say how long the list is, so the call of `push` cannot be made: `push` needs a list
// shorter than `INT_MAX`. Derived from fnptr_build_loop.c.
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

typedef bool test_fn(int value);

void filter(struct node **n, test_fn *keep)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n))
    CERASTES_REQUIRES(keep != NULL)
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n) && nodes_count(*n) <= cerastes_old_value(nodes_count(*n)))
    CERASTES_DECREASES(nodes_count(*n))
{
  struct node *node = *n;
  if (node != NULL) {
    CERASTES_UNFOLD(nodes(node));
    if (keep(node->value)) {
      filter(&node->next, keep);
      CERASTES_FOLD(nodes(node));
    } else {
      struct node *next = node->next;
      free(node);
      *n = next;
      filter(n, keep);
    }
  }
}

void push(struct node **n, int value)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n) && nodes_count(*n) < INT_MAX)
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n) && nodes_count(*n) == cerastes_old_value(nodes_count(*n)) + 1)
{
  struct node *m = (struct node *)malloc(sizeof(struct node));
  if (m == NULL) {
    abort();
  }
  struct node *rest = *n;
  m->next = rest;
  m->value = value;
  CERASTES_FOLD(nodes(m));
  *n = m;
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

static bool is_positive(int value)
{
  return value > 0;
}

// tag::loop[]
int main(void)
{
  struct node *head = NULL;
  CERASTES_FOLD(nodes(head));
  int i = 0;
  CERASTES_INVARIANT(nodes(head))
  CERASTES_DECREASES(5 - i)
  while (i < 5) {
    push(&head, i);
    ++i;
  }
  filter(&head, is_positive);
  nodes_dispose(head);
  return 0;
}
// end::loop[]
