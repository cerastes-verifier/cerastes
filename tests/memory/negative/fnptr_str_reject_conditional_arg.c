// expect: rejected cerastes-string @ L18
// mode: c23, c++20
// twin: tests/memory/fnptr_str_compare.c
// Pins: a call through a pointer with an argument the encoder cannot name (record 0075 item 6)
// Pre-registered from record 0076 item 5, last paragraph, and interface-notes-str.md before any run of the encoder's string half (M4.7 session 4): a prediction
#include <cerastes.h>
#include <stddef.h>

typedef int compare_fn(const char *a, const char *b)
    CERASTES_REQUIRES(cerastes_string(a) && cerastes_string(b))
    CERASTES_ENSURES(r, cerastes_string(a) && cerastes_string(b) && 0 <= r && r <= 1);

int use(compare_fn *f, int c)
    CERASTES_REQUIRES(f != NULL)
{
  char a[4] = "abc";
  char b[4] = "xyz";
  return f(c != 0 ? a : b, "x");  // <- here
}
