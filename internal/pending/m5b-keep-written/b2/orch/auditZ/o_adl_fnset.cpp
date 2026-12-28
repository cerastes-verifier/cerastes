#include <cerastes.h>
namespace N { struct S { int a; }; int g(void (*q)(int), bool p) CERASTES_ENSURES(r, r == 4) { return 4; }
}
void h(int) {}
void h(N::S) {}
int g(void (*q)(int), char* p) CERASTES_ENSURES(r, r == 1) { return 1; }
int main() CERASTES_ENSURES(r, r == 1) { return g(h, "ab"); }
