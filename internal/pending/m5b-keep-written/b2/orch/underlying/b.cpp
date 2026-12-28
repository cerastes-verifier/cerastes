#include <cerastes.h>
#include <atomic>
#include <type_traits>
int pick(int) CERASTES_ENSURES(r, r == 1) { return 1; }
int pick(unsigned) CERASTES_ENSURES(r, r == 2) { return 2; }
int f() CERASTES_ENSURES(r, r == 2) { std::underlying_type_t<std::memory_order> x = 0; return pick(x); }
int main() { return f(); }
