#include <cerastes.h>
char g(int* p, int k);
int g(unsigned short p, long k);
int f() CERASTES_ENSURES(r, r == 4) { char b[sizeof(g((long)0, 1))] = {}; return (int)sizeof(b); }
int main() { return f(); }
