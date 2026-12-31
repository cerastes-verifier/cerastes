#include <utility>
#include <type_traits>
#include <vector>
#include <cerastes.h>
int hh(char*, int); char hh(long, long);
int a; int k; struct BF { unsigned b : 3; };
typedef std::pair<short, int> earlier; typedef std::pair<short, decltype(hh(int{}, 1))> later;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 8) { return (int)sizeof(later); }
