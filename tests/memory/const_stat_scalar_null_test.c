// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a null test of a pointer local that holds `&K`: the block's address is not null
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <stddef.h>

static const int K = 5;

int holder(void)
    CERASTES_ENSURES(r, r == 5)
{
  const int *p = &K;
  if (p == NULL) {
    return 0;
  }
  return *p;
}

int main(void)
{
  const int *p = &K;
  CERASTES_CHECK(p != NULL);
  int r = p != NULL ? holder() : 0;
  CERASTES_CHECK(r == 5);
  (void)r;
  return 0;
}
