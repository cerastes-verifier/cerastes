#include <cerastes.h>
#include <type_traits>
#include <string>
#include <utility>
int pk(int) CERASTES_ENSURES(r, r == 4) { return 4; }
int pk(long) CERASTES_ENSURES(r, r == 8) { return 8; }
int main();
int f() CERASTES_ENSURES(r, r == 4) { std::remove_const<std::conditional_t<(sizeof(std::string) == 24), int, long>>::type x = 0; return pk(x); } int main() { return f(); }
