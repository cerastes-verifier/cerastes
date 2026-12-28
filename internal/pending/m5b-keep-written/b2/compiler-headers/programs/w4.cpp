#include <cerastes.h>
#include <xmmintrin.h>
int main() CERASTES_ENSURES(r, r == 3) { auto x = _MM_ROUND_NEAREST; x = 3000000000u; return (int)(x / 1000000000); }
