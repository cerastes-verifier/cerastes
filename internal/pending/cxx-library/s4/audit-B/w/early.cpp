#include <cerastes.h>
#define STR(...) #__VA_ARGS__
#define XSTR(...) STR(__VA_ARGS__)
static_assert(true, XSTR(
#include "../p/libstdcxx_line.h"
));
#include <cstddef>
#include "../p/libstdcxx_line.h"
;
int main() CERASTES_ENSURES(r, r == 0) { return 0; }
