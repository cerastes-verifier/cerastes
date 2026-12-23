// expect: rejected cerastes-unsupported_declaration @ L12
// mode: c23, c++20
// twin: tests/memory/fnptr_block_extern.c
// Pins: record 0012: a block-scope `extern` with no definition in the unit is refused for every type (the function pointer's own refusal is gone with Part C)
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int use(int x)
{
  extern int (*hook)(int);  // <- here
  return hook != NULL ? hook(x) : x;
}
