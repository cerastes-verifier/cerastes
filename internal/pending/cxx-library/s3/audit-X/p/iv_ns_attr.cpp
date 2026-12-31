#include <cerastes.h>
namespace [[]] cerastes { inline int f2(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == old<unsigned char>(n)) { return 1; } }
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return 1; }
