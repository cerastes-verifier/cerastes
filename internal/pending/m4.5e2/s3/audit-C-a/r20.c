// audit C-a item 6: &p[1] as a value inside an INDEX of a contract (question 515: refused for p + 1; is the Subscript form refused?)
#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
void r20(int *p, int *q, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 3 && p[(&p[1] == q) ? 1 : 2] == 0) { (void)p; (void)q; }
