#include <cerastes.h>
#include <cstddef>
#define ID(x) x
#define ID2(x) x
#define STR(...) #__VA_ARGS__
#define XSTR(...) STR(__VA_ARGS__)
#define LP (
#define CALL(x) ID2 LP x )
CALL(CERASTES_BUILT_WITH_LIBSTDCXX(16));
int main() { return 0; }
