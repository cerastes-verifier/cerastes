// expect: rejected cerastes-unsupported_declaration @ L21
// mode: c23, c++20
// twin: tests/memory/static_local_ext_owning_cover_not_escaped.c
// Pins: record 0076 item 8 (M8): an `owning` `static` local that a contract hands out (`return &s;` under `owns(*r)`), carried by a declared-only function: refused
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct buf
{
  int* data CERASTES_OWNING;
  int n;
};

void fire(void)
    CERASTES_ENSURES(true);

struct buf* where(void)
    CERASTES_ENSURES(r, cerastes_owns(*r))
{
  static struct buf s;  // <- here
  fire();
  return &s;
}
