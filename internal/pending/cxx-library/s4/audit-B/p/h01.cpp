#include <cerastes.h>
#include <cstddef>
#define STR(...) #__VA_ARGS__
#define XSTR(...) STR(__VA_ARGS__)
[[vendor::note(
#include "libcxx_line.h"
)]] int marker;
constexpr int size = sizeof(XSTR(
#include "libcxx_line.h"
));
int f() CERASTES_PRE(true) CERASTES_POST(r: r == 0);
int main() { static_assert(size == 1); return 0; }
