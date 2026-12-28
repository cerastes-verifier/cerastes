#include <cstdlib>
#include <cerastes.h>
namespace a::b { int vlibc_memcpy(int) { return 1; } }
int f() CERASTES_ENSURES(r, r == 1) { return 1; }
