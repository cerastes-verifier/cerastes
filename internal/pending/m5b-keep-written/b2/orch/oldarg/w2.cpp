#include <cerastes.h>
#include <type_traits>
int hh(char*, int);
char hh(long, long);
int s1(int n) CERASTES_ENSURES(r, r == (int)(cerastes::seq<int>(300)[0]));
int s1(int n) CERASTES_ENSURES(r, r == (int)(cerastes::seq<std::remove_const<decltype(hh(int{}, 1))>::type>(300)[0])) { return 300; }
