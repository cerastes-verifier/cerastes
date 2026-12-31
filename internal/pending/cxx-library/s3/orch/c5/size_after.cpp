#include <string>
#include <utility>
#include <cerastes.h>
typedef decltype(std::declval<std::string&>()) T; int f() CERASTES_ENSURES(r, r == 32) { return (int)sizeof(std::string); }
