// expect: verified
// WRONG PROGRAM THAT VERIFIES (p3base, prover): the front end and g++-16 return 8, clang++-21 returns 1.  Nothing in this file has the attribute: glibc declares `abort` noreturn.
#include <cerastes.h>
#include <cstdlib>
#include <type_traits>
#include <vector>
void ey() noexcept;
int f() CERASTES_ENSURES(r, r == 8) { return (int)sizeof(std::conjunction<std::is_same<decltype(&std::abort), decltype(&ey)>, std::allocator<long>>::value_type); }
