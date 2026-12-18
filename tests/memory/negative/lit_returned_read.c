// expect: error lifetime @ L18
// expect: error permission @ L19
// expect: error null-dereference @ L19
// expect: error out-of-bounds @ L19
// mode: c23, c++20
// twin: tests/memory/lit_returned_unread.c
// Pins: a literal returned by a callee and read in its caller: not readable there (go-c1.md D3, record 0075 item 10 amended (e): the liveness row every pointer no atom covers fails, `lifetime`, not `permission`; the read permission row fails at the same read too, as for any pointer no atom covers: UNCERTAIN whether the run reports one error or both). CORRECTED under question 160 (first run on frozen/c1): the lifetime row fails at the first use, the assignment `p = name()` (line of the first marker), and the read reports `permission`, `null-dereference` and `out-of-bounds` (each a fail-closed row of a pointer no atom covers, one cause: the pointee is unknown); the pre-registered lines were lifetime and permission at the read
// Pre-registered from record 0075 item 10 (Part C1), before any run: lifetime (and permission) at the marked line (the read); now lifetime at the call's assignment and three rows at the read
#include <cerastes.h>
#include <stddef.h>
const char *name(void)
{
  return "abc";
}

int caller(void)
{
  const char *p = name();  // <- here
  return p[0];  // <- here
}
