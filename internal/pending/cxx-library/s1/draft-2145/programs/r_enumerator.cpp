#include <cstdlib>
#include <cerastes.h>
namespace n { enum E { vlibc_abs = 1 }; }
int f() CERASTES_ENSURES(r, r == 1) { return 1; }
