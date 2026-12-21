// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 6: a call through a pointer in a loop; the parameter's `f != NULL` holds in the body
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

void visit(int i)
{
  (void)i;
}

void each(void (*f)(int), int n)
    CERASTES_REQUIRES(f != NULL && 0 <= n)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  for (; i < n; ++i) {
    f(i);
  }
}

void use(void)
{
  each(visit, 3);
}
