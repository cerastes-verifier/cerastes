#include <cerastes.h>
#include <type_traits>
int hh(char*, int);
char hh(long, long);
int pk(int) CERASTES_ENSURES(r, r == 4) { return 4; }
int pk(char) CERASTES_ENSURES(r, r == 1) { return 1; }
int main();
int f() CERASTES_ENSURES(r, r == 4) { return pk(std::remove_reference<decltype(hh(int{}, 1))>::type(0)); } int main() { return f(); }
