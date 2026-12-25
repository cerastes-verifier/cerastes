// expect: error lifetime @ L24
// mode: c23, c++20
// twin: tests/memory/const_obj_local_loop_body.c
// Pins: a callee keeps a share of a frozen scalar of a loop body just before a `break`: the exit at the `break` states the const share
// Pre-registered from record 0078 item 2 (Part L), before any run
// Part L has no `permission` twin of its own: before Part C a frozen local cannot be written without a conversion the front end or cerastes refuses
#include <cerastes.h>
#include <stddef.h>

// Another unit defines it: it keeps the share it is given.
void keep(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p));

int use(int n)
    CERASTES_REQUIRES(0 <= n && n <= 10)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    const int c = i;
    if (i == 5) {
      keep(&c);
      break;  // <- here
    }
    i++;
  }
  return i;
}
