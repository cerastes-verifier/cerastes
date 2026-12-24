#include <cerastes.h>
struct Y;
void f(void) { (void)sizeof(struct __attribute__((aligned(64))) Y *); }
struct Y { char c; int v; };
int g(void) CERASTES_ENSURES(r, r == 64) { return (int)sizeof(struct Y); }
