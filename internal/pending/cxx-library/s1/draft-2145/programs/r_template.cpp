#include <cstdlib>
#include <cerastes.h>
namespace n { template<class T> int vlibc_abs(T) { return 7; } }
int f() CERASTES_ENSURES(r, r == 1) { return 1; }
