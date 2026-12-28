#include <cerastes.h>
#include <type_traits>
int hh(char*, int);
char hh(long, long);
int pk(int) CERASTES_ENSURES(r, r == 4) { return 4; }
int pk(char) CERASTES_ENSURES(r, r == 1) { return 1; }
int main();
int f() CERASTES_ENSURES(r, r == 4) { return (int)sizeof(std::enable_if<sizeof(decltype(hh(int{}, 1))) == 4, int>::type); } int main() { return f(); }
