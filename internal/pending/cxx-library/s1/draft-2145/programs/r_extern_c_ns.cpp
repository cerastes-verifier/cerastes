#include <cerastes.h>
namespace n { extern "C" int vlibc_abs(int); }
int f() CERASTES_ENSURES(r, r == 1) { return 1; }
