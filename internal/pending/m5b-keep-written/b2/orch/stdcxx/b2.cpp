#include <cerastes.h>
#include <type_traits>
int hh(char*, int);
char hh(long, long);
int pk(int) CERASTES_ENSURES(r, r == 4) { return 4; }
int pk(char) CERASTES_ENSURES(r, r == 1) { return 1; }
int main();
int f() CERASTES_ENSURES(r, r == 4) { std::remove_const<decltype(hh(int{}, 1))>::type x = 0; return pk(x); } int main() { return f(); }
