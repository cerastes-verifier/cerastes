#include <cerastes.h>
int f() CERASTES_ENSURES(r, r == 1) { int x = 1; decltype(auto) y = __extension__ x; y = 5; return x; }
int main() { return f(); }
