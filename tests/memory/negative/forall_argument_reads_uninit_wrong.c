// expect: error uninitialized @ L26
// expect: error uninitialized @ L38
// expect: error uninitialized @ L49
// mode: c23, c++20
// twin: tests/memory/forall_argument_reads_check.c
// Pins: 0082 item 8 (A1) twin: a count that reads memory never written: a local whose address is taken, the member of a local structure whose array is written, and a local of the first kind in a loop invariant; `keeps` does not use the value, so the read's own row is the one fault
// Pre-registered from record 0082 item 8 (A1), before the code
#include <cerastes.h>
#include <stddef.h>

struct stack {
  int items[4];
  int top;
};

CERASTES_PURE bool keeps(int i, const int *a, int n, [[maybe_unused]] int m)
{
  return !(0 <= i && i < n) || a[i] - a[i] == 0;
}

int local(void)
{
  [[maybe_unused]] int a[4] = {1, 2, 3, 4};
  int count;
  int *pc = &count;
  CERASTES_CHECK(cerastes_forall(keeps, a, 4, count)); // <- local
  *pc = 4;
  return count;
}

int member(void)
{
  struct stack s;
  s.items[0] = 1;
  s.items[1] = 1;
  s.items[2] = 1;
  s.items[3] = 1;
  CERASTES_CHECK(cerastes_forall(keeps, s.items, 4, s.top)); // <- member
  s.top = 4;
  return s.top;
}

int loop_count(void)
{
  [[maybe_unused]] int a[4] = {1, 2, 3, 4};
  int count;
  int *pc = &count;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1 && cerastes_forall(keeps, a, 4, count)) // <- loop
  CERASTES_DECREASES(1 - i)
  while (i < 1) {
    i = i + 1;
  }
  *pc = 4;
  return count;
}
