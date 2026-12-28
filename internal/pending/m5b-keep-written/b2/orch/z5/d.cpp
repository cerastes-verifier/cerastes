#include <cerastes.h>
#include <string>
#include <type_traits>
#include <utility>
#include <tuple>
int main() CERASTES_ENSURES(r, r == 24) { return (int)std::integral_constant<int, (int)sizeof(std::string)>{}; }
