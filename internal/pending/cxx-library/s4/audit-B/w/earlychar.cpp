#include <cerastes.h>
#define STR(...) #__VA_ARGS__
#define XSTR(...) STR(__VA_ARGS__)
enum { FIRST = XSTR(
#include "../p/libstdcxx_line.h"
)[15] };
#include <cstddef>
#include "../p/libstdcxx_line.h"
;
int main() CERASTES_ENSURES(r, r == FIRST) { return '_'; }
