// Ported from Safe C (github.com/safe-c-project/safe-c @ e1fc236614b7), clang/utils/safe-c/holes/blind3/count-behind-pointer-aliased.c.
// Licence of the origin: Apache-2.0 WITH LLVM-exception (the project's LICENSE.TXT). Changed for cerastes: Safe C's
// qualifiers removed, _Take written out, contracts added, the length check that Safe C compiles in is written as an if.
// Wrong, at line 22: the length is read through n and raised through m, the same object; p[4] of int[4].
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

static void f(int *p, int *n, int *m)
    CERASTES_REQUIRES(cerastes_owns(*m) && cerastes_reads(*n) && *n == 4 && cerastes_owns_range(p, 4))
    CERASTES_ENSURES(cerastes_owns(*m) && cerastes_reads(*n) && cerastes_owns_range(p, 4))
{
  *m = 5;
  if (4 < *n) {
    p[4] = 1;
  }
}
int main(void)
{
  int a[4] = {};
  int k = 4;
  f(a, &k, &k);
  return 0;
}
