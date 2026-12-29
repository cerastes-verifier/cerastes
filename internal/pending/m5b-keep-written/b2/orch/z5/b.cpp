#include <cerastes.h>
#include <string>
#include <type_traits>
#include <utility>
#include <tuple>
int g(std::pair<int, int>) CERASTES_ENSURES(r, r == 1) { return 1; } int g(std::pair<long, int>) CERASTES_ENSURES(r, r == 2) { return 2; } int main() CERASTES_ENSURES(r, r == 1) { return g(std::pair<std::conditional_t<(sizeof(std::string) == 24), int, long>, int>{}); }
