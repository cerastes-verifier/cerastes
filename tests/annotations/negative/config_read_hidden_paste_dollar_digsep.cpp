// expect: rejected cerastes-config_macro_read @ L10
// GCC refuses the shape under -Werror=expansion-to-defined, so there is no native-ok line (dropped after the first run on c6, question 160)
// mode: c++20
// twin: tests/annotations/config_own_macro_cpp.cpp
// Pins: Audit A2's B1 in C++20 (the probe d01.cpp; g++-16 and clang++-21 -O2 take the branch the verifier did not): `0'$'` between the paste and the front of the line hides it from the shared reader; refused at the `#if` line
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" and Audit A2 (build/m4.6/s10/auditor-report-a2-1.md, its probe j1/d01.cpp), before any run on c6 (it is not frozen yet): route (b) at the `#if` line. The test-mutator confirms or corrects the line on c6 (question 160). CORRECTED after its first run on c6 (question 160): the `native-ok` line is dropped (replaced by a plain comment so no line moves): g++ -Wall -Wextra -Werror reports "this use of 'defined' may not be portable [-Werror=expansion-to-defined]" at the `#if` line, the very shape pinned; clang accepts it. The verifier verdict passed unchanged.
#include <cerastes.h>
#define DROP(x)
#define D(a, b) (DROP(0'$') defined(a ## b) DROP('9'9))
#if D(__OPTI, MIZE__)
#define SEEN 1
#else
#define SEEN 0
#endif
int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return SEEN;
}
