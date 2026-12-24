#include <cerastes.h>
struct Y;
extern struct __attribute__((packed)) Y *gp;
struct Y { char c; int v; };
int g(void) CERASTES_ENSURES(r, r == 5) { return (int)sizeof(struct Y); }
