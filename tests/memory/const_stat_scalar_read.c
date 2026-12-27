// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a `const` scalar of static storage whose address is taken (internal and external linkage, zero, negative) is read through pointer locals, one of them behind a written cast that drops `const`; its uses by name stay the folded value
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <stddef.h>

static const int K = 5;
const int G = 6;
static const int Z = 0;
static const int N = -7;

int main(void)
{
  const int *p = &K;
  const int *q = &G;
  const int *z = &Z;
  const int *n = &N;
  int *w = (int *)&K;
  CERASTES_CHECK(*p == 5 && *q == 6 && *z == 0 && *n == -7 && *w == 5);
  CERASTES_CHECK(K == 5 && G == 6);
  return (*p + *q + *z + *n + *w) - (K + G + Z + N + K);
}
