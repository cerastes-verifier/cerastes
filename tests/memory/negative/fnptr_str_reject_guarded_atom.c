// expect: rejected cerastes-string @ L10
// mode: c23, c++20
// twin: tests/memory/fnptr_str_compare.c
// Pins: a string atom under a guard in a contract type's contract (record 0075 item 3 as for a function)
// Pre-registered from record 0076 item 5, last paragraph, and interface-notes-str.md before any run of the encoder's string half (M4.7 session 4): a prediction
#include <cerastes.h>
#include <stddef.h>

typedef int maybe_fn(const char *s)
    CERASTES_REQUIRES(s == NULL || cerastes_string(s));  // <- here

int use(maybe_fn *f)
{
  return f != NULL;
}
