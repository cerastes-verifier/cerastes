#include <cstdlib>
#include <cerastes.h>
namespace m {} namespace n { namespace vlibc_abs = m; }
int f() CERASTES_ENSURES(r, r == 1) { return 1; }
