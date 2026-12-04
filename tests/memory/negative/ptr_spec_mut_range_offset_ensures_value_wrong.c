// expect: error postcondition @ L14
// mode: c23, c++20
// twin: tests/memory/ptr_spec_range_offset_get_set.c
// Pins: record 0067 item 10: closes the S55 survivor groups of the exit rows of `owns_range(p + 1, n)` with a count PARAMETER (ptr_spec_range_offset_read_below_wrong.c's rows 70 and 71): the function gives the whole range back, so the permission, flag and value-range rows of the exit all hold and ONLY the clause `p[1] == 7` fails (postcondition at the closing brace); an exit row whose guard were `true` or widened to include element 0 would add a `permission` or `uninitialized` error
// Pre-registered from record 0067 item 10, before any run: one `postcondition` at the closing brace in both modes
#include <cerastes.h>

void store_eight(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && 1 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p + 1, n) && p[1] == 7)
{
  (void)n;
  p[1] = 8;
}  // <- here
