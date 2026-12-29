#include <cerastes.h>
#include <type_traits>
int hh(char*, int);
char hh(long, long);
int pk(int (*)(int));
char pk(int (*)(char));
int f(int n) CERASTES_ENSURES(r, r == (int)sizeof(decltype(pk(nullptr ? (int (*)(std::remove_const<int>::type))nullptr : nullptr))));
int f(int n) CERASTES_ENSURES(r, r == (int)sizeof(decltype(pk(nullptr ? (int (*)(std::remove_const<decltype(hh(int{}, 1))>::type))nullptr : nullptr)))) { return 4; }
