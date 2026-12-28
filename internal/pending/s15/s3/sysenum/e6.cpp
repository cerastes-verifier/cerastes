#include <regex>
#include <cerastes.h>
namespace rc = std::regex_constants;
int g[3];
constexpr int* q[2] = {&g[rc::error_collate], nullptr};
bool f() CERASTES_ENSURES(r, r) { return q[0] == &g[1]; }
