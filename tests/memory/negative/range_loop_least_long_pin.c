// expect: error permission @ L26
// mode: c23, c++20
// twin: tests/memory/range_loop_least_while.c
// Pins: PIN, fail closed, home M8 (internal/notes/m8.md; record 0081 item 6's time rule, clause (e): keeping calls times loops times chunks is five or more, here three keeping calls, three loops and one chunk): the program is CORRECT and is refused. Each loop leaves one more chunk behind and each later statement sums over them: a wrong program of this shape with the least share gets no answer within Silicon's limit
// Pre-registered from record 0081 item 6 before its first run
#include <cerastes.h>
#include <stddef.h>

// keeps a share of its cell and gives the liveness cell back
void keep_slot(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

int f(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 5 && n < 1000)
{
  [[maybe_unused]] int a = p[2];
  int s = 0;
  keep_slot(&p[1]);
  keep_slot(&p[2]);
  keep_slot(&p[3]);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && a == p[2]) CERASTES_DECREASES(n - i) while (i < n) { // <- here
    if (p[i] == 7) {
      s = 1;
    }
    i++;
  }
  int j = 0;
  CERASTES_INVARIANT(0 <= j && j <= n && a == p[2]) CERASTES_DECREASES(n - j) while (j < n) {
    if (p[j] == 8) {
      s = 1;
    }
    j++;
  }
  int k = 0;
  CERASTES_INVARIANT(0 <= k && k <= n && a == p[2]) CERASTES_DECREASES(n - k) while (k < n) {
    if (p[k] == 9) {
      s = 1;
    }
    k++;
  }
  CERASTES_CHECK(a == p[2]);
  return s;
}
