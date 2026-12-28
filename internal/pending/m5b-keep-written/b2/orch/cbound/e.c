#include <cerastes.h>
int f(int x) CERASTES_ENSURES(r, r == 1) { switch (1) { case _Generic(*u8"a", char: 1, default: 2): return 1; default: return 2; } }
int main(void) { return f(0); }
