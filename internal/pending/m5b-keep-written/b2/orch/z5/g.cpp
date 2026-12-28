#include <cerastes.h>
#include <string>
#include <type_traits>
#include <utility>
#include <tuple>
int main() CERASTES_ENSURES(r, r == 8) { std::pair<std::conditional_t<(sizeof(std::string) == 24), int, long>, int> p; return (int)sizeof(p); }
