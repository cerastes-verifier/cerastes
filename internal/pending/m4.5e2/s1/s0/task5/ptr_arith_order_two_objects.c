// expect: error pointer-comparison @ L22
// expect: error pointer-comparison @ L28
// expect: error pointer-comparison @ L33
// mode: c23, c++20
// twin: tests/memory/ptr_arith_order.c
// Pins: 0065 item 5: &a[0] < &b[0] across two arrays: pointer-comparison ("compares p and q for order, which may not point into one object"), and &s.x < &s.y of two members of one structure (members are different blocks: 0028 item 16's listed gap, reported as record 0065 item 5 says); and &g < &h of two different globals (not folded: item 5's one-object row)
// Pre-registered from record 0065 item 5, before any run
#include <cerastes.h>

static int g = 0;
static int h = 0;

struct S {
  int x;
  int y;
};

int across(void)
{
  int a[3] = {1, 2, 3};
  int b[3] = {4, 5, 6};
  return &a[0] < &b[0];  // <- here
}

int members(void)
{
  struct S s = {1, 2};
  return &s.x < &s.y;  // <- here
}

int globals(void)
{
  return &g < &h;  // <- here
}
