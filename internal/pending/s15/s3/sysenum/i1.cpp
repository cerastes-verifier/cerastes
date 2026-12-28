#include <regex>
#include <cerastes.h>
namespace rc = std::regex_constants;
constexpr bool b[2] = {false, true};
constexpr bool x = b[rc::error_collate];
bool f() CERASTES_ENSURES(r, r) { return x; }
