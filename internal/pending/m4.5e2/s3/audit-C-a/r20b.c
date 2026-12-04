// audit C-a item 6: &p[9] as a value inside an index, with no room: is its bound row asserted anywhere? (n > 3 only)
#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
void r20(int *p, int *q, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 3 && p[(&p[9] == q) ? 1 : 2] == 0) { (void)p; (void)q; }
