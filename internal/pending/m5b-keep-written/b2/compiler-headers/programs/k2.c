#include <cerastes.h>
#include <xmmintrin.h>
int main(void) CERASTES_ENSURES(r, r == 3) { __auto_type x = _MM_MASK_MASK; x = 3000000000u; return (int)(x / 1000000000); }
