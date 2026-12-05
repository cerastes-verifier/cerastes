// expect: rejected cerastes-predicate @ L14
// mode: c23, c++20
// twin: tests/memory/pred_create_dispose.c
// Pins: 0069 item 1 (home M4.5f2: a block atom on a structure with a pointer member): tag `predicate` at the predicate, once
// Pre-registered from record 0069 item 1, before any run; a block atom on a structure with a pointer member (a list node)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  int v;
  struct node *next;
};

CERASTES_PREDICATE bool node(struct node *n)  // <- here
{
  return cerastes_owns_block(n);
}

void use(struct node *n)
    CERASTES_REQUIRES(node(n))
{
  (void)n;
}
