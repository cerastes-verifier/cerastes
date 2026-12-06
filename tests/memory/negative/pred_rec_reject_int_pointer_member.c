// expect: rejected cerastes-predicate @ L14
// mode: c23, c++20
// twin: tests/memory/pred_rec_nodes_forms.c
// Pins: 0070 item 1 (home M8): a block atom on a structure with a pointer member that is not a pointer to a structure (`int *p`): tag `predicate` at the predicate, once
// Pre-registered from record 0070 item 1, before any run; one rejection: `predicate` at the predicate (item 1 admits only links, pointers to a structure)
#include <cerastes.h>
#include <stdlib.h>

struct holder {
  int *p;
  int v;
};

CERASTES_PREDICATE bool holder(struct holder *h)  // <- here
{
  return cerastes_owns_block(h);
}

void use(struct holder *h)
    CERASTES_REQUIRES(holder(h))
{
  (void)h;
}
