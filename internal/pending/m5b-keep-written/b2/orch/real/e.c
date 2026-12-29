#include <cerastes.h>
int f(void) CERASTES_ENSURES(r, r == 0) { int x = 1; int y = __imag__ x; return y; }
int main(void) { return f(); }
