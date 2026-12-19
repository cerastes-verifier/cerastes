// expect: error uninitialized @ L12
// mode: c23, c++20
// twin: tests/memory/main_args_local.c
// Pins: 0075 item 17 (S7 test-mutator-m3), the flag row of a load of a `char *` CELL (the row `loc(block, off + 0).d_ptr_schar` that argv[i]'s load prints, here failing for a local array of `char *` whose first element has no value): one uninitialized error at the load, the cell is held (a local owns it) so the flag row is the only one that fails
// Pre-registered from record 0075 item 17 (Part M), before any run: uninitialized at the marked line
#include <cerastes.h>
#include <stddef.h>

int main(int argc, char **argv)
{
  char *a[2];
  char *q = a[0];  // <- here
  (void)argc;
  (void)argv;
  return q != NULL;
}
