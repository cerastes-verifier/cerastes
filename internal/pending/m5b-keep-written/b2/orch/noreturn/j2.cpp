// expect: verified
#include <cerastes.h>
#include <type_traits>
#include <vector>
__attribute__((noreturn)) void ex(int);
void ey(int);
int pk(int) CERASTES_ENSURES(r, r == 0) { return 0; }
int pk(long) CERASTES_ENSURES(r, r == 1) { return 1; }
int f() CERASTES_ENSURES(r, r == 1) { std::conjunction<std::is_same<decltype(&ex), decltype(&ey)>, std::allocator<long>>::value_type t = 0; return pk(t); }
