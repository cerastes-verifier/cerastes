#include <type_traits>
#include <cerastes.h>
extern "C" int abs(int);
int k;
typedef std::conditional_t<false, int, char> earlier;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return (int)sizeof(std::conditional_t<noexcept(abs(k)), int, char>); }
