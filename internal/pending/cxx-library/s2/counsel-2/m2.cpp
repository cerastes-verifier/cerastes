#include <stdlib.h>
#define vlibc_abs(x) zz(int); namespace M { int labs(long); } int zz2(int)
#include <vlibc/stdlib.h>
#undef vlibc_abs
namespace M { int labs(short) { return 7; } int t() { return labs(1L); } }
int main() { return M::t(); }
