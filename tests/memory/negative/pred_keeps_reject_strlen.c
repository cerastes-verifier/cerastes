// expect: rejected cerastes-unsupported_annotation @ L44
// mode: c23, c++20
// twin: tests/memory/pred_loop_dispose.c
// Pins: `cerastes_strlen` in the clause is refused as a memory read (Audit CB should-fix 3: record 0077 item 11 does not name it)
// Written from Audit CB of S14 before any run of a build that refuses it; one rejection
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

struct stack {
  struct node *head;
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

int walkl(const char *t)
    CERASTES_REQUIRES(cerastes_string(t))
    CERASTES_ENSURES(r, cerastes_string(t) && r >= 0)
{
  struct node *n = NULL;
  CERASTES_FOLD(nodes(n));
  
  int i = 0;
  CERASTES_INVARIANT(nodes(n) && 0 <= i && i <= INT_MAX - nodes_count(n))
  CERASTES_DECREASES(nodes_count(n))
  CERASTES_KEEPS(cerastes_strlen(t) < 5, true)  // <- here
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    n = n->next;
    i++;
  }
  return i;
}
