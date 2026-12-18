// expect: error out-of-bounds @ L12
// expect: error permission @ L12
// mode: c23, c++20
// twin: tests/memory/lit_subscript_var.c
// Pins: a signed index with no lower bound (requires i < 4 only): a negative index is outside the literal (the bound row's lower half) Calibrated against part-c-vir.md 1.1: the bound row is provable only for 0 <= i < size and the permission is held only on the block's cells, so both rows fail at the read; whether the run reports both or only the first is UNCERTAIN
// Pre-registered from record 0075 items 8 and 10 (Part C1), before any run: out-of-bounds and permission at the marked line [UNCERTAIN: one or both]
#include <cerastes.h>
#include <stddef.h>
int at(int i)
    CERASTES_REQUIRES(i < 4)
{
  return "abc"[i];  // <- here
}
