#include <cerastes.h>
namespace c9 = cerastes;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == c9::old<unsigned char>(n)) { return 1; }
