#include <cstdlib>
#include <cerastes.h>
namespace n { auto vlibc_abs = [](long) { return 7; }; }
int f() CERASTES_ENSURES(r, r == 1) { return 1; }
