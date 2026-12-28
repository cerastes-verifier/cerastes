#include <cerastes.h>
int g(int* p, int k) CERASTES_ENSURES(r, r == 1) { return 1; }
int g(unsigned short p, long k) CERASTES_ENSURES(r, r == 4) { return 4; }
int f() CERASTES_ENSURES(r, r == 4) { return g((long)0, 1); }
int main() { return f(); }
