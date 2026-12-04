// audit C-a item 6: a difference with a null constant operand in a requires
#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
void r32(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 3 && p - (int *)NULL == 0) { (void)p; }
