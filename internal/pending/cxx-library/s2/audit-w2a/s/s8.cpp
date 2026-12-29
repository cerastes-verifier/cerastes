#include <stdlib.h>
#undef _STDLIB_H
#include <vlibc/stdlib.h>
#ifdef CERASTES_H
#define ARM 1
#else
#define ARM 2
#endif
int arm(void) [[cerastes::ensures(r, r == 1)]] { return ARM; }
int main() { return arm(); }
