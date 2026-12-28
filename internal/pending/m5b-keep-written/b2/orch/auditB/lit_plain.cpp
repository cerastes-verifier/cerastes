#include <cerastes.h>

int f() CERASTES_ENSURES(r, r == 8) { return (int)sizeof(9223372036854775808); }
int main() { return f(); }
