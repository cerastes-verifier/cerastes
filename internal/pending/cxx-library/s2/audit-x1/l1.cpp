#include <string>
#include <vlibc/cstdlib>
#ifndef VLIBC_CSTDLIB
#line 6 "/usr/include/stdlib.h"
#endif
#define CAT_(a, b, c) a##b##c
#define CAT(a, b, c) CAT_(a, b, c)
long CAT(vlibc, _, abs)(long x) [[cerastes::ensures(r, r == 7)]] { return 7; }
int arm(void) [[cerastes::ensures(r, r == 1)]] { return static_cast<int>(CAT(vlibc, _, abs)(-1)); }
#include <vlibc/stdlib.h>
int two(int vlibc_, int abs) { return 0; }
int main() { return arm(); }
