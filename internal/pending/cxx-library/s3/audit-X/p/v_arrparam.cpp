#include <type_traits>
#include <cerastes.h>
int hh(char*, int); char hh(long, long);
char gl(int (*)(const char)); long gl(int (*)(const int));
#define L const decltype(hh(int{}, 1))
#define M decltype(hh(int{}, 1))
char gp(int (*)(const char*)); long gp(int (*)(const int*));
int f(int n) CERASTES_ENSURES(r, r == (int)sizeof(decltype(gp((int (*)(const int[3]))nullptr))));
int f(int n) CERASTES_ENSURES(r, r == (int)sizeof(decltype(gp((int (*)(L[3]))nullptr)))) { return 1; }
