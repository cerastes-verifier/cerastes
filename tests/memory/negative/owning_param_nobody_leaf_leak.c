// expect: error leak @ L25
// mode: c23, c++20
// twin: tests/memory/owning_param_nobody_leaf.c
// Pins: the caller frees only where the result is neither member: the block is its own at the members too
// Pre-registered from record 0055 item 3, "Amended by S16" (question 727) before any run with the rule: leak at the closing brace of use; on the frozen base a false alarm at the free and no leak
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int *m;
  int *k;
};

int **make(CERASTES_OWNING struct cell *s)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
    CERASTES_ENSURES(r, *r == NULL || cerastes_owns_block(*r));

void use(void)
{
  struct cell c = {NULL, NULL};
  int **p = make(&c);
  if (p != &c.m && p != &c.k) {
    free(*p);
  }
}  // <- here
