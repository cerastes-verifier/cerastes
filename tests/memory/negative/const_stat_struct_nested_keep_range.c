// expect: error permission @ L23
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_nested.c
// Pins: a callee keeps the share of the array leaf alone: the holder cannot give the block back
// Pre-registered from record 0078 item 5 (Part G2), before any run of the file
#include <cerastes.h>
#include <stddef.h>

struct buf {
  int k;
  int arr[3];
};

static const struct buf B = {1, {10, 20}};

// Another unit defines it: it keeps the share of the array it is given.
void keep_range(const int *p)
    CERASTES_REQUIRES(cerastes_reads_range(p, 3));

int holder(void)
{
  keep_range(B.arr);
  return 0;  // <- here
}

int main(void)
{
  return 0;
}
