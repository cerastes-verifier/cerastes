#include <cerastes.h>
#include <cstddef>
#define ID(x) x
#define ID2(x) x
#define STR(...) #__VA_ARGS__
#define XSTR(...) STR(__VA_ARGS__)
#include "libstdcxx_line.h"
;
static_assert(true, XSTR(
#include "libstdcxx_line.h"
));
int main() { return 0; }
