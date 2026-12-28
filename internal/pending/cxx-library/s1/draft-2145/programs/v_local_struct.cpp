#include <cstdlib>
#include <cerastes.h>
int g() { struct vlibc_abs { int x; }; vlibc_abs v{1}; return v.x; }
int f() CERASTES_ENSURES(r, r == 1) { return 1; }
