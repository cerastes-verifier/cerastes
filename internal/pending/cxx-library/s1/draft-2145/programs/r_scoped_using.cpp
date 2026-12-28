#include <cstdlib>
#include <cerastes.h>
enum class E { vlibc_abs };
using enum E;
int f() CERASTES_ENSURES(r, r == 1) { return 1; }
