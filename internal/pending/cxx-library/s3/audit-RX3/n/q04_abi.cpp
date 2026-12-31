namespace __cxxabiv1 { struct fwd; }
#include <cxxabi.h>
#include <cerastes.h>
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }
