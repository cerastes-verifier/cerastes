#include <cerastes.h>
#include <type_traits>
int hh(char*, int);
char hh(long, long);
int g(int n) CERASTES_ENSURES(r, r == (int)sizeof(std::remove_const<int>::type)) { return 4; }
int f(int n) CERASTES_ENSURES(r, r == (int)cerastes::old<std::remove_const<decltype(hh(int{}, 1))>::type>(n)) { return n; }
