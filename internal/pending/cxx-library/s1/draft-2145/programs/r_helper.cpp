#include <cstring>
#include <cerastes.h>
int __vlibc_byte_same(int) { return 1; }
int f() CERASTES_ENSURES(r, r == 1) { return 1; }
