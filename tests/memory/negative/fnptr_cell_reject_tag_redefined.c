// expect: rejected cerastes-unsupported_declaration @ L21
// c-only: C++ forbids a second definition
// mode: c23
// twin: tests/memory/fnptr_cell_types_same.c
// Pins: record 0076 item 3 (C2) with record 0043 item 2: C23 lets a tag be defined again, and two function types of one signature are one type to the front end; the second definition of the tag stays refused, so no member changes its function type under one tag
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int first_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

typedef int other_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

struct slot {
  first_fn *f;
};

struct slot {  // <- here
  other_fn *f;
};

int use(struct slot *s)
{
  return s != NULL;
}
