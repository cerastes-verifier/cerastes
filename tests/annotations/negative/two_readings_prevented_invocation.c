// expect: rejected cerastes-annotation_changes_program @ L15
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/two_readings_contract_wrapper.c
// Pins: an annotation between a macro's name and its `(` prevents the invocation for cerastes and not for another compiler (probe e6): cerastes reads the definition of `F`, another compiler the definition of `k`, against its contract. Native binary (clang-21 and gcc, -std=c23; clang++-21 and g++, -std=c++20): `h()` and `k()` return 0; the claim `h` returns 1 verified before the check
// Pre-registered from record 0011 item 4, sub-item "No annotation that changes the program beside it" (question 1020), before the build with the check exists: one error, `annotation_changes_program`, at the marked line.
#include <cerastes.h>

#define ID(...) __VA_ARGS__
#define F(...) F2(void); int k(void)

int k(void)
    CERASTES_ENSURES(r, r == 1);

ID(int *F CERASTES_OWNING (void)) { return 0; }  // <- here

int h(void)
    CERASTES_ENSURES(r, r == 1)
{
  return k();
}
