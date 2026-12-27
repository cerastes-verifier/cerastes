// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 7: a transition table `static const enum state NEXT[3][2]` driven by a loop, with a zero-filled cell in the last row
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

enum state { IDLE, RUN, DONE };

static const enum state NEXT[3][2] = {{IDLE, RUN}, {RUN, DONE}, {IDLE}};

enum state run(int n)
    CERASTES_REQUIRES(0 <= n && n <= 3)
    CERASTES_ENSURES(r, (int)r == (n == 0 ? 0 : n == 1 ? 1 : n == 2 ? 2 : 0))
{
  enum state s = IDLE;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && (int)s == (i == 0 ? 0 : i == 1 ? 1 : i == 2 ? 2 : 0))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    s = NEXT[(int)s][i == 2 ? 0 : 1];
    i = i + 1;
  }
  return s;
}

int main(void)
{
  enum state s = run(2);
  CERASTES_CHECK(s == DONE && NEXT[2][1] == IDLE && NEXT[1][0] == RUN);
  return (int)s - 2;
}
