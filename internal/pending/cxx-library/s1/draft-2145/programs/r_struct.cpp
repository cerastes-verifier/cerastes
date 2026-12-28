#include <cstdlib>
#include <cerastes.h>
struct vlibc_abs { int x; };
int f() CERASTES_ENSURES(r, r == 1) { return 1; }
