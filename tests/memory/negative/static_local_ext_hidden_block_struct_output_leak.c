// expect: error leak @ L30
// mode: c23, c++20
// twin: tests/memory/static_local_ext_hidden_block_struct_output.c
// Pins: record 0076 item 8: beside that local the block of the structure's `owning` field is still handed over: not freed, it is reported
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct buf
{
  int* data CERASTES_OWNING;
  int n;
};

struct buf* get(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns(*r));

int** where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static int* last = NULL;
  return &last;
}

int use(void)
{
  struct buf* p = get();
  (void)p;
  return 0;
}  // <- here
