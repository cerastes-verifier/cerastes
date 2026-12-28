#include <cerastes.h>
#include <ios>
int g(int x) CERASTES_ENSURES(r, r == 1) { return 1; }
int g(unsigned x) CERASTES_ENSURES(r, r == 4) { return 4; }
int f() CERASTES_ENSURES(r, r == 4) { return g(std::ios_base::openmode{}); }
int main() { return f(); }
