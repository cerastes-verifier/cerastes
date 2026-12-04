// audit C-a item 6: an ordering with a cast null in a check, and with a null variable in a requires
#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
void r33(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 3) { CERASTES_CHECK(!(p < (int *)0)); }
