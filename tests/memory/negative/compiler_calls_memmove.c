// expect: rejected cerastes-unsupported_declaration @ L12
// mode: c23, c++20
// twin: tests/memory/compiler_calls_near.c
// Pins: 0076 item 8, question 838: clang at -O2 compiles the loop of `shift` to a call of `memmove`, which is bound to the
// program's definition, so no element moves and a clang binary returns 1, while the check was verified.  In C++ the
// definition is given C linkage, without which its name is mangled and replaces nothing.
#include <cerastes.h>

#ifdef __cplusplus
extern "C"
#endif
int memmove(int x)  // <- here
    CERASTES_ENSURES(r, r == x)
{
  return x;
}

static void shift(int* a, int n)
    CERASTES_REQUIRES(1 <= n && n <= 64 && cerastes_owns_range(a, n + 1) && a[1] == 1)
    CERASTES_ENSURES(cerastes_owns_range(a, n + 1) && a[0] == 1)
{
  int k = 0;
  CERASTES_INVARIANT(0 <= k && k <= n && (k != 0 || a[1] == 1) && (k == 0 || a[0] == 1))
  CERASTES_DECREASES(n - k)
  for (; k < n; ++k)
  {
    a[k] = a[k + 1];
  }
}

int main(void)
{
  int a[65] = {0};
  a[1] = 1;
  shift(a, 64);
  CERASTES_CHECK(a[0] == 1);
  return a[0] == 1 ? 0 : 1;
}
