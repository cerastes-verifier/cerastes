#include <cerastes.h>
int hh(char*, int);
char hh(long, long);
int pk(int (*)(int));
char pk(int (*)(char));
int f(int n) CERASTES_ENSURES(r, r == (int)sizeof(decltype(pk((int (*)(int))0))));
int f(int n) CERASTES_ENSURES(r, r == (int)sizeof(decltype(pk((int (*)(decltype(hh(int{}, 1))))0)))) { return 4; }
