#include <cerastes.h>
#include <type_traits>
#include <string>
#include <utility>
int pk(int) CERASTES_ENSURES(r, r == 4) { return 4; }
int pk(long) CERASTES_ENSURES(r, r == 8) { return 8; }
int main();
int f() CERASTES_ENSURES(r, r == 0) { int x = 1; return (int)std::is_reference_v<decltype(__extension__ x)>; } int main() { return f(); }
