// expect: error postcondition @ L25
// mode: c23, c++20
// twin: tests/memory/const_arr_rows_table.c
// Pins: the transition table's result claimed wrong after two steps
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

enum state { IDLE, RUN, DONE };

static const enum state NEXT[3][2] = {{IDLE, RUN}, {RUN, DONE}, {IDLE}};

int run(int n)
    CERASTES_REQUIRES(0 <= n && n <= 2)
    CERASTES_ENSURES(r, r == (n == 0 ? 0 : 1))
{
  enum state s = IDLE;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && (int)s == i)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    s = NEXT[(int)s][1];
    i = i + 1;
  }
  return s;  // <- here
}

int main(void)
{
  return 0;
}
