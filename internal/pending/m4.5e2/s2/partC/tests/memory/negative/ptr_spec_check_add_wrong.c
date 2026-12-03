// expect: error out-of-bounds @ L12
// mode: c23, c++20
// twin: tests/memory/ptr_spec_check_add.c
// Pins: 0065 item 7: a + k with k == 4 over three elements is more than one past the end: the check's bound row fails at the check (out-of-bounds; the ordering after it is assumed true by the failed row's continuation)
// Pre-registered from record 0065 item 7 (Part C), before any run: out-of-bounds at the check. UNSURE: the category (out-of-bounds by item 2's message, or check) and whether the ordering statement adds a second error at the same line
#include <cerastes.h>

void use(void)
{
  int a[3] = {1, 2, 3};
  int k = 4;
  CERASTES_CHECK(a + k >= a);  // <- here
  (void)a;
  (void)k;
}
