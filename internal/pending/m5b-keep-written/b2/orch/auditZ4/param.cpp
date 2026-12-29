#include <cerastes.h>
#include <string>
#include <tuple>
#include <type_traits>
#include <utility>
int h(int pair, int k = (int)sizeof(std::conditional_t<(sizeof(std::string) == 24), int, std::integral_constant<bool, sizeof pair < 5>>{})) CERASTES_ENSURES(r, r == k);
int h(int a, int k) { return k; }
int main() CERASTES_ENSURES(r, r == 4) { return h(0); }
