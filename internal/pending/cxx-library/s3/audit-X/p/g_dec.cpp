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
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { int i = 0; CERASTES_INVARIANT(i <= (int)sizeof(std::remove_const_t<std::conditional_t<noexcept(imaxabs(k)), int, char>>)) CERASTES_DECREASES(1 - i) while (i < 1) { ++i; } return n; }
