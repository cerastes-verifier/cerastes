#include <cerastes.h>
#include <type_traits>
int hh(char*, int);
char hh(long, long);
enum EA : int { ea };
enum EB : char { eb };
EA he(char*, int);
EB he(long, long);
struct S { int m; };
using CI = const int;
using CC = const char;
int pick(int (*p)(CI));
char pick(int (*p)(CC));
int f(int n) CERASTES_ENSURES(r, r == (int)sizeof(decltype(pick((int (*)(std::add_const<int>::type))nullptr))));
int f(int n) CERASTES_ENSURES(r, r == (int)sizeof(decltype(pick((int (*)(std::add_const<decltype(hh(int{}, 1))>::type))nullptr)))) { return 4; }
