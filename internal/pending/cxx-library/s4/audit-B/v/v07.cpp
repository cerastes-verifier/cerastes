#include <cerastes.h>
#include <cstddef>
#define ID(x) x
#define ID2(x) x
#define PASTE(a, b) a##b
#define PASTE2(a, b) PASTE(a, b)
#define STR(...) #__VA_ARGS__
#define XSTR(...) STR(__VA_ARGS__)
#define BEGIN PASTE(XS, TR) (
#define G BEGIN
static_assert(true, G CERASTES_BUILT_WITH_LIBSTDCXX(16) ));
int main() { return 0; }
