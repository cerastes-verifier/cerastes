#include <cerastes.h>
struct Y;
int f(struct __attribute__((packed)) Y *p);
struct Y { char c; int v; };
int g(void) CERASTES_ENSURES(r, r == 5) { return (int)sizeof(struct Y); }
