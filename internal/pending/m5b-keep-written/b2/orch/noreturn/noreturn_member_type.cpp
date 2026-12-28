// expect: verified
// WRONG PROGRAM THAT VERIFIES (p3base, full prover): front end and g++-16 return 1, clang++-21 returns 0 (clang keeps the GNU attribute `noreturn` in the function's type).
#include <cerastes.h>
#include <type_traits>
#include <vector>
__attribute__((noreturn)) void ex(int);
void ey(int);
int pk(int) CERASTES_ENSURES(r, r == 0) { return 0; }
int pk(long) CERASTES_ENSURES(r, r == 1) { return 1; }
typedef std::conjunction<std::is_same<decltype(&ex), decltype(&ey)>, std::allocator<long>>::value_type T;
int f() CERASTES_ENSURES(r, r == 1) { T t = 0; return pk(t); }
