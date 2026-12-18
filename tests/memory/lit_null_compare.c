// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a pointer local holding a literal compared with a null constant: a literal is an object, so it is not null (the block's facts). UNCERTAIN: S61 (b)'s fixtures state no non-null fact for LIT_k; the design must add one or this test needs a decision
// Pre-registered from record 0075 items 8 and 10 (Part C1), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
int is_null(void)
    CERASTES_ENSURES(r, r == 0)
{
  const char *p = "abc";
  return p == NULL;
}

int not_null(void)
    CERASTES_ENSURES(r, r == 1)
{
  const char *p = "abc";
  return p != NULL;
}
