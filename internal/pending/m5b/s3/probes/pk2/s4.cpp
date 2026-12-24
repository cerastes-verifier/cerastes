#include <cerastes.h>
struct Y; void f(void) { (void)sizeof(struct __attribute__((may_alias)) Y *); }
struct Y { int c; int v; };
int g(void) CERASTES_ENSURES(r, r == 1) { return (int)sizeof(struct Y) - 7; }
