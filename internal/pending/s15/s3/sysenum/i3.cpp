#include <regex>
#include <cerastes.h>
namespace rc = std::regex_constants;
int one(int v) CERASTES_ENSURES(r, r == 1) { (void)v; return 1; }
int two(int v) CERASTES_ENSURES(r, r == 2) { (void)v; return 2; }
typedef int (*fn)(int);
constexpr fn t[2] = {one, two};
int f() CERASTES_ENSURES(r, r == 2) { return t[rc::error_collate](0); }
