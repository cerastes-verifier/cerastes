#include <utility>
#include <type_traits>
#include <cerastes.h>
extern "C" void die(int) __attribute__((noreturn));
int k;
typedef std::pair<short, int> earlier; typedef std::pair<short, char> earlier2;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 8) { return (int)sizeof(std::pair<short, std::conditional_t<std::is_same_v<decltype(&die), void(*)(int)>, int, char>>); }
