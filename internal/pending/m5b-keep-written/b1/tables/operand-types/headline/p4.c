#include <cerastes.h>
int f(void) CERASTES_ENSURES(r, r == -1) { __typeof__(*u8"a") x = -1; if (x < 0) { return -1; } return 1; }
int main(void) CERASTES_ENSURES(r, r == -1) { return f(); }
