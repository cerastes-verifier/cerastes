#include <string>
#include <vlibc/cstdlib>
#ifndef VLIBC_CSTDLIB
#line 100
#endif
int arm(void) [[cerastes::ensures(r, r == 6)]] { return __builtin_LINE(); }
int main() { return arm(); }
