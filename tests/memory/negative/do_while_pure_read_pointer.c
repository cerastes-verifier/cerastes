// expect: error precondition @ L19
// expect: error precondition @ L29
// mode: c23, c++20
// twin: tests/memory/do_while_pure_read.c
// Pins: record 0086 item 9: a `pure` application over a null pointer, and over one past the end, in the invariant of a `do ... while (0)`: the rows of its argument
// Pre-registered from record 0086 (S19 Part B), written after its code and its mutation run (test-mutator-8), the lines read from the first run of the program on d1
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int value_of(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
{
  return *p;
}

void f(const int *p)
    CERASTES_REQUIRES(p == NULL)
{
  CERASTES_INVARIANT(value_of(p) == 1)
  do {
  } while (0);
  (void)p;
}

void one_past(void)
{
  int x = 1;
  [[maybe_unused]] const int *p = &x + 1;
  CERASTES_INVARIANT(value_of(p) == 1)
  do {
  } while (0);
  (void)p;
  (void)x;
}
