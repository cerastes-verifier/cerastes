#include <vlibc/string.h>
#undef VLIBC_STRING_H
#include <string.h>
#ifdef VLIBC_STRING_H
#define ARM 1
#else
#define ARM 2
#endif
int arm(void) [[cerastes::ensures(r, r == 1)]] { return ARM; }
int main(void) { return arm(); }
