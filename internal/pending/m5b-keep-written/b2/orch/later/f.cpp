#include <cerastes.h>
int hh(char*, int);
char hh(long, long);
int pk(int (*)(int));
char pk(int (*)(char));
int f(int n) CERASTES_ENSURES(r, r == (int)sizeof(char[(int)sizeof(int)]));
int f(int n) CERASTES_ENSURES(r, r == (int)sizeof(char[(int)sizeof(decltype(hh(int{}, 1)))])) { return 4; }
