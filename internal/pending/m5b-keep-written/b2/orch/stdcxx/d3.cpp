#include <cerastes.h>
#include <type_traits>
#include <string>
#include <utility>
int pk(int) CERASTES_ENSURES(r, r == 4) { return 4; }
int pk(long) CERASTES_ENSURES(r, r == 8) { return 8; }
int main();
int f() CERASTES_ENSURES(r, r == 1) { int x = 1; std::remove_const<int>::type a = 1; std::remove_const<decltype(__extension__ x)>::type y = x; y = 5; return x * a; } int main() { return f(); }
