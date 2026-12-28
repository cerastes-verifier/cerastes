#include <string.h>
#include <cerastes.h>
namespace n { bool __vlibc_bytes_equal(int) { return true; } }
int f() CERASTES_ENSURES(r, r == 1) { return 1; }
