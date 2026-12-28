#include <cerastes.h>
#include <string>
#include <type_traits>
#include <utility>
#include <tuple>
int g(std::integral_constant<int, 24>) CERASTES_ENSURES(r, r == 1) { return 1; } int g(std::integral_constant<int, 32>) CERASTES_ENSURES(r, r == 2) { return 2; } int main() CERASTES_ENSURES(r, r == 1) { return g(std::integral_constant<int, (int)sizeof(std::string)>{}); }
