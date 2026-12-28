#include <cerastes.h>
#undef CERASTES_H
#include <stdlib.h>
#ifdef CERASTES_H
#define ARM 1
#else
#define ARM 2
#endif
int arm(void) [[cerastes::ensures(r, r == 1)]] { return ARM; }
int main(void) { return arm(); }
