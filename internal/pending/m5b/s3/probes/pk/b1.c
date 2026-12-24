#include <cerastes.h>
struct Y;
int f(void *x) CERASTES_REQUIRES(sizeof(struct __attribute__((packed)) Y *) > 0);
struct Y { char c; int v; };
int g(void) CERASTES_ENSURES(r, r == 5) { return (int)sizeof(struct Y); }
