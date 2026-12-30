#include <type_traits>
#include <cerastes.h>
int hh(char*, int); char hh(long, long);
char gl(int (*)(const char)); long gl(int (*)(const int));
#define L const decltype(hh(int{}, 1))
#define M decltype(hh(int{}, 1))
long gp(int (*)(int(*)[2])); char gp(int (*)(int (*)[3]));
int f(int n) CERASTES_ENSURES(r, r == (int)sizeof(decltype(gp((int (*)(int (* const)[2]))nullptr))));
int f(int n) CERASTES_ENSURES(r, r == (int)sizeof(decltype(gp((int (*)(int (* const)[sizeof(M) == 4 ? 2 : 3]))nullptr)))) { return 1; }
