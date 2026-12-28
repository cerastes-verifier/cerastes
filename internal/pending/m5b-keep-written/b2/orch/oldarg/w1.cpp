#include <cerastes.h>
#include <type_traits>
int hh(char*, int);
char hh(long, long);
int o1(int n) CERASTES_ENSURES(r, r == (int)(cerastes::old<int>(n)));
int o1(int n) CERASTES_ENSURES(r, r == (int)(cerastes::old<std::remove_const<decltype(hh(int{}, 1))>::type>(n))) { return n; }
