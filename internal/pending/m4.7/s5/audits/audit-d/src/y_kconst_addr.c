#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
typedef int step_fn(int x) CERASTES_REQUIRES(0 <= x && x < 9) CERASTES_ENSURES(r, r >= 0);
static int inc(int x) CERASTES_REQUIRES(0 <= x && x < 9) CERASTES_ENSURES(r, r == x + 1) { return x + 1; }
static step_fn *const steps[] = {inc, inc};
int main(void) { step_fn *const *p = steps; step_fn *const **q = &p; return q == NULL; }
