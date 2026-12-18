// expect: error out-of-bounds @ L12
// expect: error permission @ L12
// mode: c23, c++20
// twin: tests/memory/lit_ptr_local_init.c
// Pins: p[4] of a pointer to "abc" reads past the terminator: the bound row and the read permission each fail at the read (two real cases at one line, as char_index_pointer_negative.c). Calibrated against part-c-vir.md 1.1: the bound row is provable only for 0 <= i < size and the permission is held only on the block's cells, so both rows fail at the read; whether the run reports both or only the first is UNCERTAIN
// Pre-registered from record 0075 items 8, 9 and 10 (Part C1), before any run: out-of-bounds and permission at the marked line
#include <cerastes.h>
#include <stddef.h>
int past(void)
{
  const char *p = "abc";
  return p[4];  // <- here
}
