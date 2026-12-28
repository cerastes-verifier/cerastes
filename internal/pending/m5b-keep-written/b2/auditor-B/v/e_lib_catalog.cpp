#include <cerastes.h>
#include <locale>
int g(int x) CERASTES_ENSURES(r, r == 1) { return 1; }
int g(long x) CERASTES_ENSURES(r, r == 4) { return 4; }
int f() CERASTES_ENSURES(r, r == 4) { return g(std::messages_base::catalog{}); }
int main() { return f(); }
