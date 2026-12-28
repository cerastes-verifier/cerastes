#include <cerastes.h>
#include <ios>
#include <type_traits>
int pick(int) CERASTES_ENSURES(r, r == 1) { return 1; }
int pick(unsigned) CERASTES_ENSURES(r, r == 2) { return 2; }
int pick(long) CERASTES_ENSURES(r, r == 3) { return 3; }
int pick(long long) CERASTES_ENSURES(r, r == 4) { return 4; }
int f() CERASTES_ENSURES(r, r == 4) { std::make_signed_t<std::streamoff> x = 0; return pick(x); }
int main() CERASTES_ENSURES(r, r == 4) { return f(); }
