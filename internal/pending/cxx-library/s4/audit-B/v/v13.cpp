#include <cerastes.h>
#include <cstddef>
#define ID(x) x
#define ID2(x) x
#define PASTE(a, b) a##b
#define PASTE2(a, b) PASTE(a, b)
#define STR(...) #__VA_ARGS__
#define XSTR(...) STR(__VA_ARGS__)
#define DROP(x)
#define E DROP(
CERASTES_BUILT_WITH_LIBSTDCXX(16); E CERASTES_BUILT_WITH_LIBSTDCXX(16) )
int main() { return 0; }
