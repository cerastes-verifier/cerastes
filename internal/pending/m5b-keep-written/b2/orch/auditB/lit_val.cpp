#include <cerastes.h>

int f() CERASTES_ENSURES(r, r == 1) { return ~9223372036854775808 > 0 ? 1 : 0; }
int main() { return f(); }
