#include <atomic>
#include <cstdlib>
#include <type_traits>
#include <cerastes.h>

int pick(int) CERASTES_ENSURES(r, r == 1) { return 1; }
int pick(unsigned) CERASTES_ENSURES(r, r == 2) { return 2; }
unsigned long of_a_library_call(void) CERASTES_ENSURES(r, r == 4) { [[maybe_unused]] decltype(std::abs(1)) x = 0; return sizeof x; }  // <- here
int main() { return (int)of_a_library_call(); }
