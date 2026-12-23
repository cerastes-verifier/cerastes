// expect: rejected cerastes-annotation_changes_program @ L29
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/two_readings_utf8_names.c
// Pins: the two readings differ only in a token boundary beside a name outside ASCII (`sizeof` and e-acute as two tokens, or pasted into one): the annotation picks the macro. The mirror: cerastes reads `sizeof` of the array, another compiler the pasted name (audit probe j3.c). Native binary (clang-21 and gcc, -std=c23; clang++-21 and g++, -std=c++20): `f()` returns 1; the claim 2 verified before the check saw the boundary
// Pre-registered from record 0011 item 4, sub-item "No annotation that changes the program beside it" (question 1020), before the build with the check exists: one error, `annotation_changes_program`, at the marked line.
#include <cerastes.h>

#define ID(x) x
#define CAT_(a, b) a##b
#define CAT(a, b) CAT_(a, b)
#define FIRST(a, ...) a
#define SEL(...) FIRST(__VA_OPT__(1,) 0, )
#define J1(a, b) ID(a)ID(b)
#define J0(a, b) a##b

char é[2];
const int sizeofé = 1;

int pasted(void)
    CERASTES_ENSURES(r, r == 1)
{
  return sizeofé;
}

int f(void)
    CERASTES_ENSURES(r, r == 2)
{
  return CAT(J, SEL(CERASTES_CHECK(1)))(sizeof, é);  // <- here
}
