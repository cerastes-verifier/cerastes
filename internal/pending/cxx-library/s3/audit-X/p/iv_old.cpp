#include <cerastes.h>
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == cerastes::old<unsigned char>(n)) { return 1; }
