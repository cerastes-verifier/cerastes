// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0069 items 1 and 8 (a predicate over an `int *`: the getter reads `*p`, the leaf of the pointee)
// Pre-registered from record 0069 items 1 and 8, before any run; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

CERASTES_PREDICATE bool ival(int *p)
{
  return cerastes_owns_block(p);
}

CERASTES_PURE int ival_value(int *p)
    CERASTES_REQUIRES(ival(p))
{
  return cerastes_unfolding(ival(p), *p);
}

int *create_int(int v)
    CERASTES_ENSURES(r, ival(r) && ival_value(r) == v)
{
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    abort();
  }
  *p = v;
  CERASTES_FOLD(ival(p));
  return p;
}

int int_get(int *p)
    CERASTES_REQUIRES(ival(p))
    CERASTES_ENSURES(r, ival(p) && r == cerastes_old_value(ival_value(p)) && ival_value(p) == r)
{
  CERASTES_UNFOLD(ival(p));
  int v = *p;
  CERASTES_FOLD(ival(p));
  return v;
}

void int_dispose(int *p)
    CERASTES_REQUIRES(ival(p))
{
  CERASTES_UNFOLD(ival(p));
  free(p);
}

int main(void)
{
  int *p = create_int(6);
  int v = int_get(p);
  CERASTES_CHECK(v == 6);
  (void)v;
  int_dispose(p);
  return 0;
}
