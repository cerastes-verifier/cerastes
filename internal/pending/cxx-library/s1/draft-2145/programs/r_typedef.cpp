#include <cstdlib>
#include <cerastes.h>
namespace n { typedef int vlibc_abs; }
int f() CERASTES_ENSURES(r, r == 1) { return 1; }
