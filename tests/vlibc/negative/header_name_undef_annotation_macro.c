// expect: rejected cerastes-annotation_macro_changed @ L6
// mode: c23, c++20
// Pins: record 0083 item 10's list, `#undef CERASTES_ENSURES` (the advisor's B2): the annotation-macro rule of record 0011 reports this program first, so item 10, which reports only when nothing else does, is pinned by header_name_undef.c with another macro. Registered from the run of today's build (the tag is the older rule's), 2026-12-28.
// twin: tests/vlibc/header_name_included_after_shim.c
#include <stdlib.h>
#undef CERASTES_ENSURES  // <- here
#include <cerastes.h>

#ifdef CERASTES_ENSURES
#define ARM 1
#else
#define ARM 2
#endif

int arm(void)
{
  return ARM;
}
