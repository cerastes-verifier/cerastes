#include <cstdlib>
#include <cerastes.h>
namespace n { int vlibc_aligned_alloc; }
int f() CERASTES_ENSURES(r, r == 1) { return 1; }
