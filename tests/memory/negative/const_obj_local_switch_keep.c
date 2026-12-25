// expect: error lifetime @ L20
// mode: c23, c++20
// twin: tests/memory/const_obj_local_switch_body.c
// Pins: a callee keeps a share of a frozen scalar declared directly in the last section of a `switch`: the body's one scope exit states the const share
// Pre-registered from record 0078 item 2 (Part L), before any run
#include <cerastes.h>
#include <stddef.h>

// Another unit defines it: it keeps the share it is given.
void keep(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p));

int use(int n)
{
  switch (n) {
  case 1:;
    const int k = 4;
    keep(&k);
    break;
  }  // <- here
  return 0;
}
