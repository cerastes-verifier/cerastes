// expect: rejected cerastes-unsupported_declaration @ L27
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_static_other_type.c
// Pins: record 0076 item 8 (C) (M8), question 736: parameters that are pointers to two structures without a tag with corresponding members: one C type elsewhere
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef struct {
  int a;
} left;

typedef struct {
  int a;
} right;

typedef void take_right(right *p);
typedef void take_left(left *p);

take_right **lookup(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

take_left **where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static void (*s)(left *);  // <- here
  return &s;
}

int use(void)
{
  void (**p)(right *) = lookup();
  return *p != NULL;
}
