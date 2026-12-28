#include <cerastes.h>
#include <type_traits>
int hh(char*, int);
char hh(long, long);
enum EA : int { ea };
enum EB : char { eb };
EA he(char*, int);
EB he(long, long);
struct S { int m; };
int f(int n) CERASTES_ENSURES(r, r == (int)sizeof(char[sizeof(std::remove_const<int>::type)]));
int f(int n) CERASTES_ENSURES(r, r == (int)sizeof(char[sizeof(std::remove_const<decltype(hh(int{}, 1))>::type)])) { return 4; }
