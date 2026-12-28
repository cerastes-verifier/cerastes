#include <cerastes.h>
int hh(char*, int);
char hh(long, long);
int pk(int (*)(int));
char pk(int (*)(char));
int f(int n) CERASTES_ENSURES(r, r == (int)sizeof(decltype(hh((char*)0, 1))));
int f(int n) CERASTES_ENSURES(r, r == (int)sizeof(decltype(hh(int{}, 1)))) { return 4; }
