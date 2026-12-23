// expect: error function-type:postcondition @ L58
// expect: error permission @ L68
// mode: c23, c++20
// twin: tests/memory/fnptr_join_loop_implementer.c
// Pins: Audit M S1 (p2_bad.c; expectations from the auditor's c23 observations on the merge commit b0b4fb58, c++20 not observed): the type promises more than the implementer, and a block is used after the hand-over to the type
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct acc { int bal; int n; };
void bump(struct acc *a)
    CERASTES_REQUIRES(cerastes_owns_block(a))
    CERASTES_ENSURES(cerastes_owns_block(a));

typedef int acc_fn(struct acc *o, int n)
    CERASTES_REQUIRES((o == NULL || cerastes_owns_block(o)) && 0 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0);

int f(struct acc *o, int n)
    CERASTES_REQUIRES((o == NULL || cerastes_owns_block(o)) && 0 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0 || r == -1)
{
  struct acc *q = (struct acc *)calloc(1, sizeof(struct acc));
  if (q == NULL) {
    free(o);
    return -1;
  }
  if (o != NULL) {
    o->n = 7;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_INVARIANT(o == NULL || o->n == 7)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    bump(q);
    if (o != NULL) {
      o->bal = i;
    }
    i++;
  }
  CERASTES_CHECK(o == NULL || o->n == 7);
  free(q);
  free(o);
  return 0;
}

int use(acc_fn *g)
    CERASTES_REQUIRES(g != NULL)
    CERASTES_ENSURES(r, r == 0 || r == -1)
{
  return g(NULL, 3);
}

int top(void)
{
  return use(f);  // <- here
}


int use2(acc_fn *g, struct acc *o)
    CERASTES_REQUIRES(g != NULL && cerastes_owns_block(o))
{
  o->n = 3;
  int r = g(o, 3);
  CERASTES_CHECK(r == 0);
  return o->n;  // <- here
}
