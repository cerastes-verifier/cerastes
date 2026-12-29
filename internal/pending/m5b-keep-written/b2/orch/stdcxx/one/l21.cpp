#include <atomic>
#include <cstdlib>
#include <type_traits>
#include <cerastes.h>

int pick(int) CERASTES_ENSURES(r, r == 1) { return 1; }
int pick(unsigned) CERASTES_ENSURES(r, r == 2) { return 2; }
int of_the_trait() CERASTES_ENSURES(r, r == 2) { std::underlying_type_t<std::memory_order> x = 0; return pick(x); }  // <- here
int main() { return (int)of_the_trait(); }
