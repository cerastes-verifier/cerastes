// audit C-a item 6: (p + 1)->x in a requires
#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
void r25(struct P *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 3 && (p + 1)->x == 0) { (void)p; }
