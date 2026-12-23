// expect: rejected cerastes-unsupported_expression @ L20
// expect: rejected cerastes-unsupported_expression @ L25
// expect: rejected cerastes-unsupported_expression @ L30
// expect: rejected cerastes-unsupported_expression @ L37
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_member_address.c
// Pins: record 0076 Not built (C6): the address of a function-pointer cell converted to `void *`, to `char *` and to another pointer type, and a byte routine reached through such a cast (UNSURE: the tag of the last)
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>
#include <string.h>

struct ops {
  int (*cb)(int);
  int k;
};

int as_void(struct ops *s)
{
  return (void *)&s->cb == NULL;  // <- here
}

int as_char(struct ops *s)
{
  return (char *)&s->cb != NULL;  // <- here
}

int as_object(struct ops *s)
{
  int *q = (int *)&s->cb;  // <- here
  return q != NULL;
}

int through_char(void)
{
  int (*p)(int) = NULL;
  memset((char *)&p, 0, sizeof p);  // <- here
  return p == NULL;
}
