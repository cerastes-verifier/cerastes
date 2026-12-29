#include <cerastes.h>
#include <type_traits>
int hh(char*, int);
char hh(long, long);
int pk(int (*)(int));
char pk(int (*)(char));
int f(int n) CERASTES_ENSURES(r, r == (int)sizeof(decltype(((int (*)(std::remove_const<int>::type))0)(1))));
int f(int n) CERASTES_ENSURES(r, r == (int)sizeof(decltype(((std::remove_const<decltype(hh(int{}, 1))>::type (*)(int))0)(1)))) { return 4; }
