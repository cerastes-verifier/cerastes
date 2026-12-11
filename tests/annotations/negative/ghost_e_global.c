// expect: rejected cerastes-ghost @ L9
// mode: c23, c++20
// twin: tests/annotations/seq_in_check.c
// Pins: 0074 items 13 and 15 and the plan's §1 (a ghost variable at file scope: the fork parses it, cerastes refuses it); STAYS refused, home M8 (a ghost global is not built: neither Part G nor Part L lifts it)
// Pre-registered from record 0074 (Part E), before any run and before the edg-backend reported the refusal: one rejection with the tag `ghost` (the message names M8) at the declaration; the first run may correct the form of the expect line (tag spelling), never its line or the verdict, with the reason written here (question 160). No native-ok: the raw attribute is an unknown scoped attribute to Apple clang and GCC (a warning, an error under `-Werror`), as in ghost_raw_check_wrong.c (which replaced ghost_e_local_raw.c)
#include <cerastes.h>
#include <stddef.h>

[[cerastes::ghost(int g = 0)]];  // <- here

int keep(int x)
{
  return x;
}
