// expect: rejected cerastes-ghost @ L12
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/seq_in_check.c
// Pins: 0074 items 13 (b) and 15 (a ghost local, written with the macro), refused by Part E (every spec-only entity and statement); lifted by Part G (ghost locals and ghost assignments), which re-expects this test and the others named ghost_e_*.c of its forms
// Pre-registered from record 0074 (Part E), before any run and before the edg-backend reported the refusal: one rejection with the tag `ghost` (the message names Part G) at the declaration; the first run may correct the form of the expect line (tag spelling), never its line or the verdict, with the reason written here (question 160). native-ok: the macro is nothing to another compiler
#include <cerastes.h>
#include <stddef.h>

int keep(int x)
{
  CERASTES_GHOST(int g = 0);  // <- here
  return x;
}
