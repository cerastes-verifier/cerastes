#include <type_traits>
#include <cerastes.h>
extern "C" long imaxabs(long);
long k;
static_assert(sizeof(std::remove_const_t<std::conditional_t<noexcept(imaxabs(k)), int, char>>) >= 1);
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return (int)sizeof(std::remove_const_t<char>); }
