#include <string>
#include <vlibc/cstdlib>
#include <cerastes.h>
#ifdef VLIBC_CSTDLIB
#define ARM 1
#else
#include "b4.h"
#endif
int f() CERASTES_ENSURES(r, r == 1) { return ARM; }
int main() { return f(); }
