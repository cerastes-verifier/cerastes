#include <type_traits>
#include <cerastes.h>
int hh(char*, int); char hh(long, long);
char gl(int (*)(const char)); long gl(int (*)(const int));
#define L const decltype(hh(int{}, 1))
#define M decltype(hh(int{}, 1))
char gr(const char (*)(int)); long gr(const int (*)(int));
int f(int n) CERASTES_ENSURES(r, r == (int)sizeof(decltype(gr((const int (*)(int))nullptr))));
int f(int n) CERASTES_ENSURES(r, r == (int)sizeof(decltype(gr((L (*)(int))nullptr)))) { return 1; }
