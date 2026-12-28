// expect: verified
// expect: native-ok
// mode: c23
// c-only: a `const` object without an initializer is C only
// Pins: C's `static const int k;` without an initializer (zero) has its address taken, at file scope and in a function
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <stddef.h>

static const int K;

int holder(void)
    CERASTES_ENSURES(r, r == 0)
{
  static const int k;
  const int *p = &k;
  const int *q = &K;
  return *p + *q;
}

int main(void)
{
  int v = holder();
  CERASTES_CHECK(v == 0 && K == 0);
  (void)v;
  return 0;
}
