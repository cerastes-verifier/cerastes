#include <atomic>
#include <cstdlib>
#include <type_traits>
#include <cerastes.h>

int pick(int) CERASTES_ENSURES(r, r == 1) { return 1; }
int pick(unsigned) CERASTES_ENSURES(r, r == 2) { return 2; }
unsigned long of_its_size() CERASTES_ENSURES(r, r == 4) { return sizeof(std::underlying_type_t<std::memory_order>); }  // <- here
int main() { return (int)of_its_size(); }
