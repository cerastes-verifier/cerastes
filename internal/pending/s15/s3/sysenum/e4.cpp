#include <regex>
#include <cerastes.h>
namespace rc = std::regex_constants;
constexpr bool b[2] = {rc::error_collate == 1, true};
bool f() CERASTES_ENSURES(r, r) { return b[0]; }
