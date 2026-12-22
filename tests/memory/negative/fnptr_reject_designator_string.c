// expect: rejected cerastes-unsupported_expression @ L18
// mode: c23, c++20
// twin: tests/memory/fnptr_conv_sites.c
// Pins: record 0076 item Not built (the encoder's addition): a designator of a function whose contract holds `cerastes_string`
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

size_t first(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s))
{
  return s[0] != 0;
}

int use(void)
{
  size_t (*p)(const char *) = first;  // <- here
  return p != NULL;
}
