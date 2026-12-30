#include <type_traits>
#include <cerastes.h>
int hh(char*, int); char hh(long, long);
char gl(int (*)(const char)); long gl(int (*)(const int));
#define L const decltype(hh(int{}, 1))
#define M decltype(hh(int{}, 1))
char gp(int (*)(const char(*)[2])); long gp(int (*)(const char (*)[3]));
int f(int n) CERASTES_ENSURES(r, r == (int)sizeof(decltype(gp((int (*)(const int[][2]))nullptr))));
int f(int n) CERASTES_ENSURES(r, r == (int)sizeof(decltype(gp((int (*)(const int[][sizeof(M) == 4 ? 2 : 3]))nullptr)))) { return 1; }
