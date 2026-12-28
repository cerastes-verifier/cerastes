// expect: error lifetime @ L29
// mode: c23, c++20
// twin: tests/memory/const_mem_loop_body.c
// Pins: a callee keeps a share just before the `continue`: the exit states the const share and fails
// Pre-registered from record 0078 item 10 (Part M), before any run
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

// Another unit defines it: it keeps the share it is given.
void keep(const struct item *p)
    CERASTES_REQUIRES(cerastes_reads(*p));

int walk(int n)
    CERASTES_REQUIRES(0 <= n && n <= 10)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    struct item a = {i, 1};
    if (a.id == 1) {
      keep(&a);
      i++;
      continue;  // <- here
    }
    i++;
  }
  return 0;
}
