#include <cerastes.h>
struct Y;
void f(void *x) { (void)(struct __attribute__((packed)) Y *)x; }
struct Y { char c; int v; };
int g(void) CERASTES_ENSURES(r, r == 5) { return (int)sizeof(struct Y); }
