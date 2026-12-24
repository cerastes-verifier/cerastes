#include <cerastes.h>
union Y; void f(void) { (void)sizeof(union __attribute__((transparent_union)) Y *); }
union Y { int c; int v; };
int g(void) CERASTES_ENSURES(r, r == 1) { return (int)sizeof(union Y) - 3; }
