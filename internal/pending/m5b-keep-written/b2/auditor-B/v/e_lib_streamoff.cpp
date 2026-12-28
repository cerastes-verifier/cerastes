#include <cerastes.h>
#include <ios>
int g(long x) CERASTES_ENSURES(r, r == 1) { return 1; }
int g(long long x) CERASTES_ENSURES(r, r == 4) { return 4; }
int f() CERASTES_ENSURES(r, r == 4) { return g(std::streamoff{}); }
int main() { return f(); }
