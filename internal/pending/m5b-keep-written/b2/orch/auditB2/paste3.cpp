#include <cerastes.h>
#define BIG(x) x##000000000000000000
int f() CERASTES_ENSURES(r, r == 1) { return ~BIG(10) > 0 ? 1 : 0; }
int main() { return f(); }
