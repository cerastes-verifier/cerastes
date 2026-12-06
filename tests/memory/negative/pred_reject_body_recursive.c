// expect: rejected cerastes-predicate @ L15
// mode: c23, c++20
// twin: tests/memory/pred_create_dispose.c
// Pins: 0069 item 1 (home M8: the guard is inside the `&&`, not the exact `p == NULL || (...)` that M4.5f2 reads, record 0070 item 1): tag `predicate` at the predicate, once
// Pre-registered from record 0069 item 1, before any run; a recursive predicate whose null guard is inside the `&&` (`n->next == NULL || list(n->next)`)
#include <cerastes.h>
#include <stdlib.h>
#include <stddef.h>

struct node {
  int v;
  struct node *next;
};

CERASTES_PREDICATE bool list(struct node *n)  // <- here
{
  return cerastes_owns_block(n) && (n->next == NULL || list(n->next));
}

void use(struct node *n)
    CERASTES_REQUIRES(list(n))
{
  (void)n;
}
