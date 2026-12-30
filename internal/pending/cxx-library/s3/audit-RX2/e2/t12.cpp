#include <variant>
#include <string>
#include <optional>
#include <functional>
#include <cerastes.h>
typedef std::variant<std::monostate, int, std::string> V; typedef std::optional<std::reference_wrapper<int>> O;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }
