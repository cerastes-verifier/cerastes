#include <cerastes.h>
#include <stddef.h>
typedef int step_fn(int x) CERASTES_REQUIRES(0 <= x && x < 1000) CERASTES_ENSURES(r, 0 <= r && r <= 1000);
static int inc(int x) CERASTES_REQUIRES(0 <= x && x < 1000) CERASTES_ENSURES(r, r == x + 1) { return x + 1; }
static int bad(int x) CERASTES_ENSURES(r, r == 5000) { (void)x; return 5000; }
struct ops { step_fn *f; };
int run(void) { static struct ops table = { inc }; return table.f(3); } /* BAD: may be null */
int main(void) { return 0; }
