#include <vlibc/stdlib.h>
#include <vlibc/string.h>
#include <cerastes.h>
int f(int x) CERASTES_REQUIRES(-5 < x && x < 5) CERASTES_ENSURES(r, 0 <= r) { return vlibc_abs(x); }
int main() { return 0; }
