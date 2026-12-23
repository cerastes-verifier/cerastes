// expect: rejected cerastes-unsupported_declaration @ L19
// mode: c23, c++20
// twin: tests/memory/fnptr_ext_owning_cover_not_escaped.c
// Pins: record 0076 item 8 (M8): an `owning` `static` local that a contract hands out, carried by the trusted method of a function type: refused
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct buf
{
  int* data CERASTES_OWNING;
  int n;
};

struct buf* where(int (*f)(int))
    CERASTES_REQUIRES(f != NULL)
    CERASTES_ENSURES(r, cerastes_owns(*r))
{
  static struct buf s;  // <- here
  f(1);
  return &s;
}
