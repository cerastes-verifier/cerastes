#include <cerastes.h>
#include <type_traits>
#include <string>
#include <utility>
int pk(int) CERASTES_ENSURES(r, r == 4) { return 4; }
int pk(long) CERASTES_ENSURES(r, r == 8) { return 8; }
int main();
int f() CERASTES_ENSURES(r, r == 0) { return std::is_reference<decltype(__extension__ std::declval<int>())>::value ? 1 : 0; } int main() { return f(); }
