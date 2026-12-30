#include <utility>
#include <type_traits>
#include <memory>
#include <vector>
#include <cerastes.h>
extern "C" long imaxabs(long);
long k;
struct Node { int v; };
int ov(char (*)[4]); char ov(char (*)[1]);
typedef std::remove_const_t<int> earlier; typedef std::remove_const_t<char> earlier2;
typedef std::pair<short, int> e5; typedef std::pair<short, char> e6; typedef std::pair<Node, char> e7;
CERASTES_PURE int pf(int x) CERASTES_ENSURES(r, r == x) { return x * (int)sizeof(std::remove_const_t<std::conditional_t<noexcept(imaxabs(k)), int, char>>); }
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }
