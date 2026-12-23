// expect: rejected cerastes-unsupported_expression @ L13
// mode: c23, c++20
// twin: tests/memory/fnptr_conv_sites.c
// Pins: record 0076 item Not built: a designator of a library routine
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

#include <stdlib.h>

int use(void)
{
  int (*p)(const char *) = atoi;  // <- here
  return p != NULL;
}
