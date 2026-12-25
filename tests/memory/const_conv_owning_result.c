// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 3 (S15, question 1522); was `negative/reject_owning_const_result.c`: `owning` on a function that returns a pointer to `const`
#include <cerastes.h>
#include <stddef.h>

CERASTES_OWNING const int *mk(void) { return 0; }
