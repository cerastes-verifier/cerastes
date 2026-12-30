#include <utility>
#include <type_traits>
#include <vector>
#include <cerastes.h>
int hh(char*, int); char hh(long, long);
int a; int k; struct BF { unsigned b : 3; };
typedef std::pair<short, int> earlier;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 8) { return (int)sizeof(std::pair<short, std::conditional_t<__is_same(decltype(BF().b + 0), int), int, char>>); }
