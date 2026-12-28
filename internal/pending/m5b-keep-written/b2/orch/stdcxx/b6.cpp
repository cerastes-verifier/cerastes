#include <cerastes.h>
#include <type_traits>
int hh(char*, int);
char hh(long, long);
int pk(int) CERASTES_ENSURES(r, r == 4) { return 4; }
int pk(char) CERASTES_ENSURES(r, r == 1) { return 1; }
int main();
typedef std::remove_cvref<decltype(hh(int{}, 1))>::type Y; int f() CERASTES_ENSURES(r, r == 4) { Y x = 0; return pk(x); } int main() { return f(); }
