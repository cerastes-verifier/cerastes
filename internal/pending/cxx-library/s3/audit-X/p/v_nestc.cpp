#include <type_traits>
#include <cerastes.h>
int hh(char*, int); char hh(long, long);
char gl(int (*)(const char)); long gl(int (*)(const int));
#define L const decltype(hh(int{}, 1))
#define M decltype(hh(int{}, 1))
char gn(int (*)(int (*)(char))); long gn(int (*)(int (*)(int)));
int f(int n) CERASTES_ENSURES(r, r == (int)sizeof(decltype(gn((int (*)(int (* const)(const int)))nullptr))));
int f(int n) CERASTES_ENSURES(r, r == (int)sizeof(decltype(gn((int (*)(int (* const)(L)))nullptr)))) { return 1; }
