#include <cerastes.h>
#include <cstddef>
#define ID(x) x
#define ID2(x) x
#define STR(...) #__VA_ARGS__
#define XSTR(...) STR(__VA_ARGS__)
#define EMPTY
#define DEFER(x) x EMPTY
static_assert(true, DEFER(XSTR)(CERASTES_BUILT_WITH_LIBSTDCXX(16)));
int main() { return 0; }
