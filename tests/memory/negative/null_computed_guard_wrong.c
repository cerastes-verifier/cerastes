// expect: rejected cerastes-predicate @ L10
// c-only: C++ has no null pointer constant but `0` and `nullptr`
// twin: tests/memory/null_written_forms.c
// Pins: question 2018: a predicate's null guard is read only where its null is written; a computed one is no guard, so the body has no predicate's shape (it was accepted on `main`)
#include <cerastes.h>

struct node { struct node* next; };

CERASTES_PREDICATE bool nodes(struct node* n);
CERASTES_PREDICATE bool nodes(struct node* n)  // <- here
{
  return n == (1 - 1) || (cerastes_owns_block(n) && nodes(n->next));
}

void touch(struct node* n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(nodes(n))
{
  (void)n;
}
