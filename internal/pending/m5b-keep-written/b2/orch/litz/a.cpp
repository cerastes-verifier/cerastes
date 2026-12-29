#include <cerastes.h>
int f() CERASTES_ENSURES(r, r == 1) { return 0x8000000000000000z > 0 ? 1 : 0; }
int main() { return f(); }
