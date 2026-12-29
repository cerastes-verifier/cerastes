#pragma push_macro("VLIBC_STDLIB_H")
#include <vlibc/stdlib.h>
#pragma pop_macro("VLIBC_STDLIB_H")
#include <stdlib.h>
#ifdef VLIBC_STDLIB_H
#define ARM 1
#else
#define ARM 2
#endif
int arm(void) [[cerastes::ensures(r, r == 1)]] { return ARM; }
int main(void) { return arm(); }
