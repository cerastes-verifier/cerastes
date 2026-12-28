// expect: frontend-warning bad_macro_redef @ L9
// mode: c23, c++20
// Pins: question 2014 and the fork's 0045: a macro redefined without `#undef` between `push_macro` and `pop_macro` comes back with the pushed definition (g++ 16 and clang 21: 1)
// Pre-registered from record 0084 (C1, C3) before half B's encoder exists
#include <cerastes.h>

#define N 1
#pragma push_macro("N")
#define N 2
#undef N
#pragma pop_macro("N")

static_assert(N == 1, "pop_macro gives back the definition that was pushed");
