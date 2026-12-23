#include <cerastes.h>
#include <stddef.h>
typedef int step_fn(int x) CERASTES_REQUIRES(0 <= x && x < 1000) CERASTES_ENSURES(r, 0 <= r && r <= 1000);
static int inc(int x) CERASTES_REQUIRES(0 <= x && x < 1000) CERASTES_ENSURES(r, r == x + 1) { return x + 1; }
static int bad(int x) CERASTES_ENSURES(r, r == 5000) { (void)x; return 5000; }
static int zero(int x) CERASTES_ENSURES(r, r == 0) { (void)x; return 0; }
step_fn *pick(int k) CERASTES_ENSURES(r, r == inc || r == zero) { return k ? inc : zero; }
int main(void) { step_fn *p = pick(1); return p(3); }
