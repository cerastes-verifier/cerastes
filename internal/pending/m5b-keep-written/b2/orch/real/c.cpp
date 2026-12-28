#include <cerastes.h>
int f() CERASTES_ENSURES(r, r == 1) { int x = 1; int y = __real__ x; return y; }
int main() { return f(); }
