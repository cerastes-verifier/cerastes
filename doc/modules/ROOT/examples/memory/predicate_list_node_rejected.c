// expect: rejected cerastes-predicate @ L12
// mode: c23, c++20
// A predicate over a structure with a pointer member (a list node) is not read yet (home: M4.5f2).
// tag::source[]
#include <cerastes.h>

struct node {
  int v;
  struct node *next;
};

CERASTES_PREDICATE bool node(struct node *n)
{
  return cerastes_owns_block(n);
}

void use(struct node *n)
    CERASTES_REQUIRES(node(n))
{
  (void)n;
}
// end::source[]
