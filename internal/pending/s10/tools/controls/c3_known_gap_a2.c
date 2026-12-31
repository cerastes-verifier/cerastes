// bench-expect c23: verified ; verified, runs clean
// bench-expect c++20: verified ; verified, runs clean
// bench-witness: none
// Probe a2 of internal/pending/s23/planning/probes (a2_inv_dead_local.c), word for word, plus a `main` that calls f.
#include <cerastes.h>
#include <stddef.h>
void f(void)
{
  int *p = NULL;
  {
    int y = 1;
    p = &y;
  }
  int k = 0;
  CERASTES_INVARIANT(0 <= k && k <= 1)
  CERASTES_INVARIANT(p != NULL)
  CERASTES_DECREASES(1 - k)
  while (k < 1) {
    k = k + 1;
  }
}

int main(void)
{
    f();
    return 0;
}
