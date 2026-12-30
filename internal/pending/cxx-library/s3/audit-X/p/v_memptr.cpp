#include <type_traits>
#include <cerastes.h>
int hh(char*, int); char hh(long, long);
char gl(int (*)(const char)); long gl(int (*)(const int));
#define L const decltype(hh(int{}, 1))
#define M decltype(hh(int{}, 1))
struct Q { int v; }; char gm(int (Q::*)(char)); long gm(int (Q::*)(int));
int f(int n) CERASTES_ENSURES(r, r == (int)sizeof(decltype(gm((int (Q::*)(const int))nullptr))));
int f(int n) CERASTES_ENSURES(r, r == (int)sizeof(decltype(gm((int (Q::*)(L))nullptr)))) { return 1; }
