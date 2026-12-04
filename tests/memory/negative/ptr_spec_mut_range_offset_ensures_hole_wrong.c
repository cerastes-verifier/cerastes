// expect: error postcondition @ L15
// mode: c23, c++20
// twin: tests/memory/ptr_spec_range_offset_markers.c
// Pins: record 0067 item 10: closes the S55 survivor groups of the exit rows of `owns_range(p + 1, n)` with a count PARAMETER (ptr_spec_range_offset_read_below_wrong.c's rows 70 and 71, ptr_spec_range_offset_block_freed_wrong.c's rows 108 and 112): the `must_init` filler writes p[2] and p[3] but leaves p[1] unwritten, so at the closing brace only the flag row of the promised range fails (postcondition); the permission rows of the exit hold
// Pre-registered from record 0067 item 10, before any run: one `postcondition` at the closing brace in both modes (the markers_partial twin's form, with the count a parameter that `requires` pins to 3)
#include <cerastes.h>

void fill_tail(int *p CERASTES_MUST_INIT, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && n == 3)
    CERASTES_ENSURES(cerastes_owns_range(p + 1, n))
{
  (void)n;
  p[2] = 2;
  p[3] = 3;
}  // <- here
