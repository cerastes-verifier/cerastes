#include <atomic>
#include <cstdlib>
#include <type_traits>
#include <cerastes.h>

int pick(int) CERASTES_ENSURES(r, r == 1) { return 1; }
int pick(unsigned) CERASTES_ENSURES(r, r == 2) { return 2; }
int of_a_cast() CERASTES_ENSURES(r, r == 2) { return pick(static_cast<std::underlying_type_t<std::memory_order>>(0)); }  // <- here
int main() { return (int)of_a_cast(); }
