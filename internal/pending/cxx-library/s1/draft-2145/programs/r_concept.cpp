#include <cstdlib>
#include <cerastes.h>
namespace n { template<class T> concept vlibc_abs = true; }
int f() CERASTES_ENSURES(r, r == 1) { return 1; }
