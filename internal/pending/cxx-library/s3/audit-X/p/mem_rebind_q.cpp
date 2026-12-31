#include <utility>
#include <type_traits>
#include <memory>
#include <cerastes.h>
extern "C" int abs(int);
int k;
typedef std::remove_const_t<int> earlier; typedef std::remove_const_t<char> earlier2;
typedef std::conditional_t<true, int, char> e3; typedef std::conditional_t<false, int, char> e4;
typedef std::conditional<true, int, char>::type e3a; typedef std::conditional<false, int, char>::type e4a;
typedef std::pair<short, int> e5; typedef std::pair<short, char> e6;
typedef std::pointer_traits<int*>::rebind<int> e7; typedef std::pointer_traits<int*>::rebind<char> e8;
struct S1 : std::pointer_traits<int*> { int m; };
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return (int)sizeof(*(S1::rebind<std::conditional<noexcept(abs(k)), int, char>::type>)nullptr); }
