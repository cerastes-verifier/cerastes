#include <cerastes.h>
struct Y; struct __attribute__((packed)) Y; 
struct Y { char c; int v; };
int g(void) CERASTES_ENSURES(r, r == 1) { return (int)sizeof(struct Y) - 4; }
