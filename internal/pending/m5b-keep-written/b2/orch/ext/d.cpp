#include <cerastes.h>
int f() CERASTES_ENSURES(r, r == 5) { int x = 1; decltype((x)) y = x; y = 5; return x; }
int main() { return f(); }
