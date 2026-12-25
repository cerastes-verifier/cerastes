// expect: error lifetime @ L23
// mode: c23, c++20
// twin: tests/memory/const_obj_struct_copies.c
// Pins: a callee keeps a share of a member of a `const` structure initialized by a copy: the copy is the statement after which it is frozen
// Pre-registered from record 0078 item 2 (table T-I), before any run of this text
#include <cerastes.h>
#include <stddef.h>

struct S {
  int x;
  int y;
};

// Another unit defines it: it keeps the share it is given.
void keep(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p));

int use(void)
{
  struct S n = {6, 1};
  const struct S m = n;
  keep(&m.y);
  return n.x;  // <- here
}
