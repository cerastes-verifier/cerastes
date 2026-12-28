#include <cstdlib>
#include <cerastes.h>
inline namespace n { struct vlibc_abs { int x; }; }
int f() CERASTES_ENSURES(r, r == 1) { return 1; }
