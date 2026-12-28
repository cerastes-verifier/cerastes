#include <cerastes.h>
#include <string>
#include <type_traits>
#include <utility>
#include <tuple>
int main() CERASTES_ENSURES(r, r == 4) { return (int)sizeof(std::pair<std::conditional_t<(sizeof(std::string) == 24), int, long>, int>{}.first); }
