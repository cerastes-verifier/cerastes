// expect: error out-of-bounds @ L22
// expect: error out-of-bounds @ L31
// expect: error out-of-bounds @ L40
// expect: error out-of-bounds @ L49
// expect: error out-of-bounds @ L58
// mode: c23, c++20
// twin: tests/memory/ptr_arith_add_array.c
// Pins: 0065 item 2: forming a + i beyond one past the end or before the start is out-of-bounds at the form, whatever the operand order: i == 4 on three elements, i == -1, the commuted i + a with i == 4, s.a + i on an array member with i == 4, and (a + i) + j composed to 4
// Pre-registered from record 0065 item 2, before any run
#include <cerastes.h>

struct B {
  int a[3];
  int k;
};

int past_end(int i)
    CERASTES_REQUIRES(0 <= i && i <= 4)
    CERASTES_ENSURES(r, r == 1)
{
  int a[3] = {1, 2, 3};
  [[maybe_unused]] int *e = a + i;  // <- here
  return a[0];
}

int before_start(int i)
    CERASTES_REQUIRES(-1 <= i && i <= 3)
    CERASTES_ENSURES(r, r == 1)
{
  int a[3] = {1, 2, 3};
  [[maybe_unused]] int *e = a + i;  // <- here
  return a[0];
}

int commuted_past_end(int i)
    CERASTES_REQUIRES(0 <= i && i <= 4)
    CERASTES_ENSURES(r, r == 1)
{
  int a[3] = {1, 2, 3};
  [[maybe_unused]] int *e = i + a;  // <- here
  return a[0];
}

int member_past_end(int i)
    CERASTES_REQUIRES(0 <= i && i <= 4)
    CERASTES_ENSURES(r, r == 1)
{
  struct B s = {{1, 2, 3}, 4};
  [[maybe_unused]] int *e = s.a + i;  // <- here
  return s.a[0];
}

int composed_past_end(int i, int j)
    CERASTES_REQUIRES(0 <= i && i <= 2 && 0 <= j && j <= 2)
    CERASTES_ENSURES(r, r == 1)
{
  int a[3] = {1, 2, 3};
  [[maybe_unused]] int *e = (a + i) + j;  // <- here
  return a[0];
}
