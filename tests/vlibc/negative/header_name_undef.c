// expect: rejected cerastes-verifier_header_name @ L7
// mode: c23, c++20
// Pins: record 0083 item 10: a write is a read: `#undef VLIBC_STDLIB_H` between the shim's reading and the program's own includes is refused (the advisor's B2 for the guards of vlibc's headers; for the annotation macros the older rule `annotation_macro_changed` reports first, header_name_undef_annotation_macro.c).
// Pre-registered from record 0083 item 10 before the run.
// twin: tests/vlibc/header_name_included_after_shim.c
#include <stdlib.h>
#undef VLIBC_STDLIB_H  // <- here
#include <cerastes.h>

#ifdef CERASTES_H
#define ARM 1
#else
#define ARM 2
#endif

int arm(void)
{
  return ARM;
}
