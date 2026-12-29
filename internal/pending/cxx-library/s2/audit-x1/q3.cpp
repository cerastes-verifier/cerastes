#ifdef __CERASTES__
#include <vlibc/stdlib.h>
#endif
int vlibc_abs(long x) [[cerastes::ensures(r, r == 7)]] { return x == 0 ? 7 : 7; }
int arm(void) [[cerastes::ensures(r, r == 1)]] { return vlibc_abs(1); }
int main() { return arm(); }
