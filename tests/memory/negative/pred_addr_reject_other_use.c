// expect: rejected cerastes-unsupported_expression @ L44
// mode: c23, c++20
// twin: tests/memory/pred_addr_list.c
// Pins: `pp = &head` anywhere in the body: `head` is not such a local, and the by-reference argument is refused
// Pre-registered from record 0076 item 17 before Part N2's code; an outcome is a prediction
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

void keep(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n))
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n))
{
  (void)n;
}

void escape(void)
{
  struct node *head = NULL;
  struct node **pp = &head;
  if (pp == NULL) {
    abort();
  }
  keep(&head);  // <- here
}
