#include <cstddef>
#include <cerastes.h>
int f() CERASTES_ENSURES(r, r == 0) { std::size_t n = std::size_t{}; return n == 0U ? 0 : 1; }
int main() { return f(); }
