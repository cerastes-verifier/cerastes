// audit C-c D: the old ordering text: a global initializer and a static assertion
#include <cerastes.h>
int g[4];
static int b = &g[1] < &g[2];
_Static_assert(&g[1] < &g[2], "order");
int f(void) { return b; }
