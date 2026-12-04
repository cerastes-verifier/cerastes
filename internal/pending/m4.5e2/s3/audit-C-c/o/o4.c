// audit C-c D: the old ordering text: a constant expression
#include <cerastes.h>
int g[4];
enum { K = &g[1] < &g[2] };
int f(void) { int a[(&g[1] < &g[2]) + 1]; a[0] = K; return a[0]; }
