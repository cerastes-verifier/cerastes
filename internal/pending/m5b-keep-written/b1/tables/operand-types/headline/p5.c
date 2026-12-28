#include <cerastes.h>
_Alignas(32) int al;
unsigned long f(void) CERASTES_ENSURES(r, r == 4) { return _Alignof(*&al); }
int main(void) CERASTES_ENSURES(r, r == 4) { return (int)f(); }
