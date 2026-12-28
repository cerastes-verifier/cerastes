// expect: verified
// WRONG PROGRAM THAT VERIFIES (p3base, full prover): the front end takes int (4), clang++-21 takes long (8).  g++-16 has no `__datasizeof`.
#include <cerastes.h>
#include <string>
#include <type_traits>
int main() CERASTES_ENSURES(r, r == 4) { return (int)(__datasizeof std::conditional_t<(sizeof(std::string) == 24), int, long>{/**/}); }
