#include <type_traits>
#include <utility>
#include <cerastes.h>
int hh(char*, int); char hh(long, long);
struct SC { const int c; };
typedef const decltype(hh(int{}, 1)) L;
int g(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1);
int g(int n) CERASTES_REQUIRES(n == 1 && (int (*)(L))nullptr == nullptr) CERASTES_ENSURES(r, r == 1);
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }
