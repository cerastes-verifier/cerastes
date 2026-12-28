#include <cerastes.h>
#include <type_traits>
int hh(char*, int);
char hh(long, long);
int pk(int (*)(int));
char pk(int (*)(char));
int f(int n) CERASTES_ENSURES(r, r == (int)sizeof(decltype(pk((int (*)(std::remove_const<int>::type))0))));
int f(int n) CERASTES_ENSURES(r, r == (int)sizeof(decltype(pk((int (*)(std::remove_const<decltype(hh(int{}, 1))>::type))0)))) { return 4; }
