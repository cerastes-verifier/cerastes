#include <vlibc/stdlib.h>
#undef cerastes_old
#undef VLIBC_STDLIB_H
#undef CERASTES_H
#include <stdlib.h>
#ifdef cerastes_old
#define ARM 1
#else
#define ARM 2
#endif
int arm(void) [[cerastes::ensures(r, r == 1)]] { return ARM; }
int main(void) { return arm(); }
