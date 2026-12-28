#include <string>
#include <type_traits>
#include <cerastes.h>
int pick(int q) CERASTES_ENSURES(r, r == 1) { return 1; }
int pick(long q) CERASTES_ENSURES(r, r == 2) { return 2; }
int f() CERASTES_ENSURES(r, r == 1) { return pick(static_cast<std::conditional_t<(sizeof(std::string) == 24), int, long>>(0)); }
int main() { return f(); }
