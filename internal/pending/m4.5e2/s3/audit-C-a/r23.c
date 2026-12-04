// audit C-a item 6: a read through p + 1 in a requires (refused by a new check.cpp rule; built later)
#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
void r23(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 3 && *(p + 1) == 0) { (void)p; }
