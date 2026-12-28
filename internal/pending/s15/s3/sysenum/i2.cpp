#include <regex>
#include <cerastes.h>
namespace rc = std::regex_constants;
int g; int h;
constexpr int* q[2] = {&h, &g};
constexpr int* x = q[rc::error_collate];
bool f() CERASTES_ENSURES(r, r) { return x == &g; }
