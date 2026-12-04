// expect: rejected cerastes-array_address_null_test @ L14
// mode: c23
// c-only: kept as a C23 file beside the C++ pin ptr_spec_reject_forall_addr_deref.cpp (`null_test`), which holds the same tag (the audit saw the C23 tag; the two files are the two modes of one construct)
// twin: tests/memory/ptr_spec_forall_addr_deref.c
// Pins: 0065 item 7's paragraph on a global array plus a constant (question 510, settled with the advisor): `check(g + 1 != NULL)` is an integer constant folded from addresses (the front end folds the comparison of an array's address with a null pointer constant), which stays refused (item 1, question 478) while `check(q == g + 1)` is built; in C23 the tag is the front end's `array_address_null_test`, as for `g == NULL` in global_array_reject_expressions.c (audit round C-a saw it; the earlier draft's unsupported_expression was a guess, corrected under question 160)
// Pre-registered from record 0065 item 7's paragraph (question 510), before any run: rejected at the check. The tag is the audit's (array_address_null_test), no longer a guess
#include <cerastes.h>
#include <stddef.h>

int g[8];

int null_test(void)
{
  CERASTES_CHECK(g + 1 != NULL);  // <- here
  return 0;
}
