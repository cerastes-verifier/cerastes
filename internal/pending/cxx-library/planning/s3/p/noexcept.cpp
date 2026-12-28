#include <string_view>
#include <cerastes.h>
int f() CERASTES_ENSURES(r, r == 1) { return noexcept(std::string_view("").find('a')); }
