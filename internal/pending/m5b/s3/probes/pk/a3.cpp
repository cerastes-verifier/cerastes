#include <cerastes.h>
struct Y;
void f(int x) { struct __attribute__((packed)) Y *p = 0; (void)p; }
struct Y { char c; int v; };
int g(void) CERASTES_ENSURES(r, r == 5) { return (int)sizeof(struct Y); }
