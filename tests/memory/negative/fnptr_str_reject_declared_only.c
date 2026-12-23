// expect: rejected cerastes-unsupported_expression @ L19
// mode: c23, c++20
// twin: tests/memory/fnptr_str_declared_only.c
// Pins: a declared-only implementer with a string the type does not give
// Pre-registered from record 0076 item 5, last paragraph, and interface-notes-str.md before any run of the encoder's string half (M4.7 session 4): a prediction
#include <cerastes.h>
#include <stddef.h>

typedef void touch_fn(const char *a)
    CERASTES_REQUIRES(cerastes_reads_range(a, 1))
    CERASTES_ENSURES(cerastes_reads_range(a, 1));

void elsewhere(const char *a)
    CERASTES_REQUIRES(cerastes_string(a))
    CERASTES_ENSURES(cerastes_string(a));

int use(void)
{
  touch_fn *f = elsewhere;  // <- here
  return f != NULL;
}
