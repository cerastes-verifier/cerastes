#include <cerastes.h>
enum E { A = 0x100000000 };
int f(void) CERASTES_ENSURES(r, r == -1) { __typeof__(-A) x = -1; if (x < 0) { return -1; } return 1; }
int main(void) CERASTES_ENSURES(r, r == -1) { return f(); }
