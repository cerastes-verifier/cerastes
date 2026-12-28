#include <cerastes.h>
struct S { char c; int m; };
unsigned long g() CERASTES_ENSURES(r, r == 4) { return sizeof(S::m); }
unsigned long h() CERASTES_ENSURES(r, r == 4) { return sizeof S::m; }
unsigned long i() CERASTES_ENSURES(r, r == 4) { return sizeof(((S*)0)->m); }
int main() { return 0; }
