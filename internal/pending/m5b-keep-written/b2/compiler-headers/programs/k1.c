#include <cerastes.h>
int main(void) CERASTES_ENSURES(r, r == 3) { __typeof__(0x0001U) x = 3000000000u; return (int)(x / 1000000000); }
