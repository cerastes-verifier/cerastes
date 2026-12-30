#include <string>
#include <utility>
#include <cerastes.h>
typedef decltype(std::declval<std::string&>()) T; int f() CERASTES_ENSURES(r, r == 8) { return (int)alignof(std::wstring); }
