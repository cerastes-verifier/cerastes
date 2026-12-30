#include <type_traits>
#include <cerastes.h>
int hh(char*, int); char hh(long, long);
char gl(int (*)(const char)); long gl(int (*)(const int));
#define L const decltype(hh(int{}, 1))
#define M decltype(hh(int{}, 1))

int f(int n) CERASTES_ENSURES(r, r == (int)sizeof(decltype(gl((int (*)(const int))nullptr))));
int f(int n) CERASTES_ENSURES(r, r == (int)sizeof(decltype(gl((int (*)(const int))nullptr)))) { return 1; }
