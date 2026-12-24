#include <cerastes.h>
struct Y; struct __attribute__((aligned(16))) Y; 
struct Y { int v; };
int g(void) CERASTES_ENSURES(r, r == 1) { return (int)sizeof(struct Y) - 15; }
