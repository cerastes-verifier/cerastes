// expect: error lifetime @ L21
// mode: c23, c++20
// twin: tests/memory/const_obj_local_exit_before.c
// Pins: a callee keeps a share of a frozen scalar just before a `goto` out of its block: the exit at the `goto` states the const share
// Pre-registered from record 0078 item 2 (Part L), before any run
// Part L has no `permission` twin of its own: before Part C a frozen local cannot be written without a conversion the front end or cerastes refuses
#include <cerastes.h>
#include <stddef.h>

// Another unit defines it: it keeps the share it is given.
void keep(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p));

int use(int n)
{
  int r = 0;
  {
    const int c = 5;
    if (n > 0) {
      keep(&c);
      goto out;  // <- here
    }
    r = c;
  }
out:
  return r;
}
