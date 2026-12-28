#include <cerastes.h>
#include <type_traits>
int hh(char*, int);
char hh(long, long);
int pk(int (*)(int));
char pk(int (*)(char));
int (*fp)(int);
int f(int n) CERASTES_ENSURES(r, r == ((void*)fp == (void*)(int (*)(std::remove_const<int>::type))fp ? 1 : 0));
int f(int n) CERASTES_ENSURES(r, r == ((void*)fp == (void*)(int (*)(std::remove_const<decltype(hh(int{}, 1))>::type))fp ? 1 : 0)) { return 1; }
