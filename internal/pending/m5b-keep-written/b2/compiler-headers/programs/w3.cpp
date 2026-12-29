#include <cerastes.h>
#include <xmmintrin.h>
int main() CERASTES_ENSURES(r, r == 3) { decltype(_MM_ROUND_MASK + 0) x = 3000000000u; return (int)(x / 1000000000); }
