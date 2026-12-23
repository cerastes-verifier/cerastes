// expect: error check @ L26
// mode: c23
// c-only: C++ refuses two function typedefs of one name and function type (question 735)
// twin: tests/memory/fnptr_ct_block_typedef.c
// Pins: record 0076 item 1: the hidden file-scope type's contract (`r == 1`) is not what a pointer of the block-scope name promises
#include <cerastes.h>
#include <stddef.h>

typedef int pick_fn(void)
    CERASTES_ENSURES(r, r == 1);

typedef int second_pick_fn(void)
    CERASTES_ENSURES(r, r == 2);

int two(void)
    CERASTES_ENSURES(r, r == 2)
{
  return 2;
}

int use(void)
{
  typedef second_pick_fn pick_fn;
  pick_fn *p = two;
  int r = p();
  CERASTES_CHECK(r == 1);  // <- here
  return r;
}
