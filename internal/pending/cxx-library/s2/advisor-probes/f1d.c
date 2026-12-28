#include <stdlib.h>
#define int long
#include <vlibc/stdlib.h>
#undef int
#include <cerastes.h>
int f(void) CERASTES_ENSURES(r, r == 4) { return (int)sizeof(vlibc_abs(1)); }
