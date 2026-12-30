#include <type_traits>
#include <cerastes.h>
int hh(char*, int); char hh(long, long);
char gl(int (*)(const char)); long gl(int (*)(const int));
#define L const decltype(hh(int{}, 1))
#define M decltype(hh(int{}, 1))
typedef int (*FA)(const int); typedef int (*FB)(L);
int f(int n) CERASTES_ENSURES(r, r == (int)sizeof(decltype(gl((FA)nullptr))));
int f(int n) CERASTES_ENSURES(r, r == (int)sizeof(decltype(gl((FB)nullptr)))) { return 1; }
