#include <cerastes.h>
namespace A { extern "C" int g(bool p) CERASTES_ENSURES(r, r == 4) { return 4; } }
namespace B { extern "C" int g(bool p); int g(char* p) CERASTES_ENSURES(r, r == 1) { return 1; }
 int f() CERASTES_ENSURES(r, r == 1) { return g("ab"); } }
int main() CERASTES_ENSURES(r, r == 1) { return B::f(); }
