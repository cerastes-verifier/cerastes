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
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 6) { return (int)sizeof(std::pair<short, std::pair<short, std::remove_const_t<decltype(ov((char (*)[noexcept(imaxabs(k)) ? 4 : 1])nullptr))>>>); }
