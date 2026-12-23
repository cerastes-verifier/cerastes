// expect: rejected cerastes-unsupported_expression @ L22
// mode: c23, c++20
// twin: tests/memory/fnptr_str_names_swapped.c
// Pins: the type gives a string on its first parameter `a` only; the implementer needs one on its second parameter, which it names `a`: by position the type gives none there
// Pre-registered from record 0076 item 5, last paragraph, and interface-notes-str.md before any run of the encoder's string half (M4.7 session 4): a prediction
#include <cerastes.h>
#include <stddef.h>

typedef int first_fn(const char *a, const char *b)
    CERASTES_REQUIRES(cerastes_string(a))
    CERASTES_ENSURES(r, cerastes_string(a));

static int second_needs(const char *b, const char *a)
    CERASTES_REQUIRES(cerastes_string(a))
    CERASTES_ENSURES(r, cerastes_string(a))
{
  return b == NULL;
}

int use(void)
{
  first_fn *f = second_needs;  // <- here
  return f != NULL;
}
