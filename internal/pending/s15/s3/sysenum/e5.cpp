#include <regex>
#include <cerastes.h>
namespace rc = std::regex_constants;
int g; int h;
constexpr int* q[2] = {rc::error_collate == 1 ? &g : &h, nullptr};
int* f() CERASTES_ENSURES(r, r == &g) { return q[0]; }
