#include <cerastes.h>
#include <xmmintrin.h>
int p(int) CERASTES_ENSURES(r, r == 1) { return 1; }
int p(unsigned) CERASTES_ENSURES(r, r == 2) { return 2; }
int main() CERASTES_ENSURES(r, r == 2) { return p(_MM_EXCEPT_INVALID); }
