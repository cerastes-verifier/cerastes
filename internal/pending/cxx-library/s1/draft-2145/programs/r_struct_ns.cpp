#include <cstdlib>
#include <cerastes.h>
namespace n { struct vlibc_malloc { int x; }; }
int f() CERASTES_ENSURES(r, r == 1) { return 1; }
