#include <cerastes.h>
struct Y;
void h(int x) { CERASTES_CHECK(sizeof(struct __attribute__((aligned(64))) Y *) > 0); }
struct Y { char c; int v; };
int g(void) CERASTES_ENSURES(r, r == 64) { return (int)sizeof(struct Y); }
