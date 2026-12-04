// expect: error check @ L12
// mode: c23, c++20
// twin: tests/memory/ptr_spec_check_add.c
// Pins: record 0067 item 10: closes the S55 survivor group "assert-dropped of the ordering row" of `check(a + k >= a ...)` (ptr_spec_check_add_wrong.c's row 67): both addresses are inside the array, so the null, object and bound rows hold and ONLY the ordering of the two addresses fails (`a + 1 >= a + 2`)
// Pre-registered from record 0067 item 10, before any run: one `check` error in both modes
#include <cerastes.h>

void use(void)
{
  int a[3] = {1, 2, 3};
  int k = 1;
  CERASTES_CHECK(a + k >= a + 2);  // <- here
  (void)a[0];
  a[0] = k;
}
