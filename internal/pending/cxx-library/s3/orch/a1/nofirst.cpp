#include <utility>
#include <type_traits>
#include <cerastes.h>
int hh(char*, int); char hh(long, long);

int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 8) { return (int)sizeof(std::pair<short, decltype(hh(int{}, 1))>); }
