#include <cerastes.h>
#include <type_traits>
#include <string>
#include <utility>
int pk(int) CERASTES_ENSURES(r, r == 4) { return 4; }
int pk(long) CERASTES_ENSURES(r, r == 8) { return 8; }
int main();
template<class T> using Id = T; int f() CERASTES_ENSURES(r, r == 1) { int x = 1; Id<decltype(__extension__ x)> y = x; y = 5; return x; } int main() { return f(); }
