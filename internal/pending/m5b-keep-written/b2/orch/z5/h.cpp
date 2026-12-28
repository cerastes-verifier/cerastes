#include <cerastes.h>
#include <string>
#include <type_traits>
#include <utility>
#include <tuple>
int main() CERASTES_ENSURES(r, r == 1) { CERASTES_CHECK(cerastes::seq<std::conditional_t<(sizeof(std::string) == 24), int, long>>{}.size() == 0); return 1; }
