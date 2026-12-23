// expect: rejected cerastes-unsupported_expression @ L22
// mode: c23, c++20
// twin: tests/memory/fnptr_str_compare.c
// Pins: an implementer that needs a string on a parameter on which the type gives none
// Pre-registered from record 0076 item 5, last paragraph, and interface-notes-str.md before any run of the encoder's string half (M4.7 session 4): a prediction
#include <cerastes.h>
#include <stddef.h>

typedef int half_fn(const char *a, const char *b)
    CERASTES_REQUIRES(cerastes_string(a))
    CERASTES_ENSURES(r, cerastes_string(a));

static int both(const char *a, const char *b)
    CERASTES_REQUIRES(cerastes_string(a) && cerastes_string(b))
    CERASTES_ENSURES(r, cerastes_string(a) && cerastes_string(b))
{
  return 0;
}

int use(void)
{
  half_fn *f = both;  // <- here
  return f != NULL;
}
