#include <cstdlib>
#include <cerastes.h>
int vlibc_helper(int x) { return x; }
int my_vlibc_abs = 1;
struct vlibc { int x; };
int f() CERASTES_ENSURES(r, r == 1) { return 1; }
