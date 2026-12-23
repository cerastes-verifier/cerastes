// expect: error lifetime @ L11
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_pp.c
// Pins: record 0076 item 9 (question 743 (a)): a `K **` parameter compared with no atom: `lifetime`, as for any pointer to pointer
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int use(int (**pp)(int))
{
  return pp != NULL;  // <- here
}
