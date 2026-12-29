#include <string.h>
#define vlibc_memcmp memcmp
#include <vlibc/string.h>
#include <cerastes.h>
int f(void) CERASTES_ENSURES(r, r == 1) { return 1; }
