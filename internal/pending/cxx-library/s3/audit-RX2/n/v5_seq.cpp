#include <utility>
#include <type_traits>
#include <iterator>
#include <memory>
#include <vector>
#include <cerastes.h>
struct SC { const int c; };
typedef std::pair<short, int> e5; typedef std::pair<short, char> e6;
int  pick(char (*)[1]);
char pick(char (*)[2]);
typedef std::pair<short, char> T1; typedef std::pair<T1, T1> T2;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 4) { return (int)sizeof(T2) - 4; }
