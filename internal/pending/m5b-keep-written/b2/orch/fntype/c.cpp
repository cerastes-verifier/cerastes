#include <cerastes.h>
#include <type_traits>
int hh(char*, int);
char hh(long, long);
int pk(int (*)(int));
char pk(int (*)(char));
struct S { int m; };
int f(int n) CERASTES_ENSURES(r, r == (int)sizeof(std::remove_const<int>::type S::*));
int f(int n) CERASTES_ENSURES(r, r == (int)sizeof(std::remove_const<decltype(hh(int{}, 1))>::type S::*)) { return 8; }
