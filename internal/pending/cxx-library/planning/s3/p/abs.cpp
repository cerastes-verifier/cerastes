#include <cstdlib>
#include <cerastes.h>
int f() CERASTES_ENSURES(r, r == 3) { return std::abs(-3); }
