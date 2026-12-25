// expect: error lifetime @ L25
// mode: c23, c++20
// twin: tests/memory/const_obj_local_arrays.c
// Pins: a callee keeps a share of one element of a frozen local table of function pointers
// Pre-registered from record 0078 item 2 (Part L), before any run
// Part L has no `permission` twin of its own: before Part C a frozen local cannot be written without a conversion the front end or cerastes refuses
#include <cerastes.h>
#include <stddef.h>

typedef int (*unop)(int);

static int inc(int x)
{
  return x;
}

// Another unit defines it: it keeps the share it is given.
void keep_fn(unop const *p)
    CERASTES_REQUIRES(cerastes_reads(*p));

int use(void)
{
  unop const t[2] = {inc, inc};
  keep_fn(&t[1]);
  return 0;  // <- here
}
