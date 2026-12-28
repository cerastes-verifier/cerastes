#include <cerastes.h>
static int vlibc_free = 3;
int f() CERASTES_ENSURES(r, r == 1) { return 1; }
