// expect: error postcondition @ L14
// mode: c23, c++20
// twin: tests/memory/ptr_spec_elem_atom_get_set.c
// Pins: record 0067 item 10: closes the S55 survivor groups of the exit rows of one element atom `owns(p[i])` (ptr_spec_elem_atom_other_element_wrong.c's rows 68 to 70): the `must_init` parameter's element is never written, so at the closing brace only the flag row of the promised element fails (postcondition); its permission rows hold
// Pre-registered from record 0067 item 10, before any run: one `postcondition` at the closing brace in both modes
#include <cerastes.h>

void skip(int *p CERASTES_MUST_INIT, int i)
    CERASTES_REQUIRES(cerastes_owns(p[i]) && 0 <= i)
    CERASTES_ENSURES(cerastes_owns(p[i]))
{
  (void)p;
  (void)i;
}  // <- here
