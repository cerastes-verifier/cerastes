#include <cerastes.h>
#include <xmmintrin.h>
int main(void) CERASTES_ENSURES(r, r == 3) { typedef __typeof__(_MM_FLUSH_ZERO_ON) T; T x = 3000000000u; return (int)(x / 1000000000); }
