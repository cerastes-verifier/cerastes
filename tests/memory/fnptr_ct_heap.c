// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 items 1, 5, 8: a contract type whose result hands over a fresh block and one that takes a block for good: the caller writes and reads the block and gives it away, nothing leaks
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

typedef int *maker_fn(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
    CERASTES_ENSURES(r, r == NULL || *r == 0);

typedef void dropper_fn(int *p)
    CERASTES_REQUIRES(p == NULL || cerastes_owns_block(p));

int *make_zero(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
    CERASTES_ENSURES(r, r == NULL || *r == 0)
{
  int *p = (int *)malloc(sizeof(int));
  if (p != NULL) {
    *p = 0;
  }
  return p;
}

void drop(int *p)
    CERASTES_REQUIRES(p == NULL || cerastes_owns_block(p))
{
  free(p);
}

int cycle(maker_fn *m, dropper_fn *d)
    CERASTES_REQUIRES(m != NULL && d != NULL)
    CERASTES_ENSURES(r, r == 0 || r == 7)
{
  int *p = m();
  if (p == NULL) {
    return 0;
  }
  CERASTES_CHECK(*p == 0);
  *p = 7;
  int v = *p;
  d(p);
  return v;
}

int use(void)
{
  return cycle(make_zero, drop);
}
