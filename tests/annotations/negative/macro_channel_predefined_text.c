// expect: rejected cerastes-program_macro_in_system_file @ L7
// mode: c23, c++20; platform: linux
// twin: tests/annotations/macro_channel_predefined_text_undef.c
// Pins: 0011 item 4 (question 624; Audit M item 5 (a)): `#define unsigned signed` before `<stddef.h>`: the program's macro is never written in the header; it is named only by the replacement list of the compiler's predefined `__SIZE_TYPE__` (`long unsigned int`), which `typedef __SIZE_TYPE__ size_t` expands, so `size_t` becomes signed. The invocation record of `unsigned` has no position of its own (`start.seq == 0`); its nearest ancestor with one is the record of `__SIZE_TYPE__`, which has a position (the compiler's `__stddef_size_t.h`, line 18, a protected file): the ancestor rule makes it a violation, reported at the program's `#define`. The twin is macro_channel_predefined_text_undef.c (the `#undef` before the include)
// Pre-registered from record 0011 item 4's sub-item "No program macro inside a trusted file" (question 624) and Audit M item 5 ((a)), before any run on frozen/m2: refused at the line marked, once, with `program_macro_in_system_file`
#include <cerastes.h>
#define unsigned signed  // <- here
#include <stddef.h>

size_t f(size_t x)
    CERASTES_ENSURES(r, r == x)
{
  return x;
}
