// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: Audit M S1 (p1_ok.c; expectations from the auditor's c23 observations on the merge commit b0b4fb58, c++20 not observed): a maybe-null structure parameter lent beside a local block in a loop that calls through a contract type
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct acc { int bal; int n; };

typedef void bump_fn(struct acc *a)
    CERASTES_REQUIRES(cerastes_owns_block(a))
    CERASTES_ENSURES(cerastes_owns_block(a));

void bump(struct acc *a)
    CERASTES_REQUIRES(cerastes_owns_block(a))
    CERASTES_ENSURES(cerastes_owns_block(a))
{
  a->bal = 1;
}

int f(bump_fn *b, struct acc *o, int n)
    CERASTES_REQUIRES(b != NULL && (o == NULL || cerastes_owns_block(o)) && 0 <= n && n <= 100)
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
    b(q);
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

int use(void)
{
  return f(bump, NULL, 3);
}
