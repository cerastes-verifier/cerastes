#include <atomic>
#include <cstdlib>
#include <type_traits>
#include <cerastes.h>

int pick(int) CERASTES_ENSURES(r, r == 1) { return 1; }
int pick(unsigned) CERASTES_ENSURES(r, r == 2) { return 2; }
int of_an_alias() CERASTES_ENSURES(r, r == 2) { using order = __underlying_type(std::memory_order); order x = 0; return pick(x); }  // <- here
int main() { return (int)of_an_alias(); }
