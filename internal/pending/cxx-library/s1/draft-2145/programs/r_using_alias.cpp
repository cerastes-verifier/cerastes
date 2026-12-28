#include <cstdlib>
#include <cerastes.h>
namespace n { using vlibc_abs = long; }
int f() CERASTES_ENSURES(r, r == 1) { return 1; }
