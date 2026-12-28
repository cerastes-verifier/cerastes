#include <cerastes.h>
#include <stdlib.h>
namespace M {
#include <vlibc/stdlib.h>
int labs(short) CERASTES_ENSURES(r, r == 7) { return 7; }
int t() CERASTES_ENSURES(r, r == 7) { return static_cast<int>(labs(1L)); }
}
int main() { return M::t(); }
