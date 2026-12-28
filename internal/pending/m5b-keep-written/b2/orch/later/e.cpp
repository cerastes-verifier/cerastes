#include <cerastes.h>
int hh(char*, int);
char hh(long, long);
int pk(int (*)(int));
char pk(int (*)(char));
int f(int n) CERASTES_ENSURES(r, r == (int)sizeof(int (*)(int)));
int f(int n) CERASTES_ENSURES(r, r == (int)sizeof(int (*)(decltype(hh(int{}, 1))))) { return 8; }
