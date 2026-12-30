#include <vector>
#include <type_traits>
#include <cstdint>
#include <cerastes.h>
enum class Color : std::uint8_t { red }; using U = std::underlying_type_t<Color>; using V = std::vector<U>;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }
