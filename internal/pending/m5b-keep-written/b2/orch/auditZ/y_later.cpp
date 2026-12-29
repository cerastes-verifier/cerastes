#include <cerastes.h>
#include <string>
#include <type_traits>
int f(int n) CERASTES_ENSURES(r, r == (int)sizeof(int));
int f(int n) CERASTES_ENSURES(r, r == (int)sizeof(std::conditional_t<(sizeof(std::string) == 24), int, long>{})) { return 4; }
int main() CERASTES_ENSURES(r, r == 4) { return f(1) + 0 * (int)sizeof(std::conditional_t<(sizeof(std::string) == 24), int, long>{}); }
