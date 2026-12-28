#include <cstdlib>
#include <cerastes.h>
namespace n { namespace vlibc_abs { int x; } }
int f() CERASTES_ENSURES(r, r == 1) { return 1; }
