// expect: error function-type:postcondition @ L37
// mode: c23, c++20
// twin: tests/memory/fnptr_str_names_swapped.c
// Pins: an implementer whose `b` is by position the type's first parameter and that answers with its length: a pairing by name would accept it
// Pre-registered from record 0076 item 5, last paragraph, and interface-notes-str.md before any run of the encoder's string half (M4.7 session 4): a prediction
#include <cerastes.h>
#include <stddef.h>

size_t my_strlen(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s))
{
  size_t i = 0;
  CERASTES_INVARIANT(i <= cerastes_strlen(s))
  CERASTES_DECREASES(cerastes_strlen(s) - i)
  while (s[i] != 0) {
    i++;
  }
  return i;
}

typedef size_t second_fn(const char *a, const char *b)
    CERASTES_REQUIRES(cerastes_string(a) && cerastes_string(b))
    CERASTES_ENSURES(r, cerastes_string(a) && cerastes_string(b) && r == cerastes_strlen(b));

static size_t swapped(const char *b, const char *a)
    CERASTES_REQUIRES(cerastes_string(b) && cerastes_string(a))
    CERASTES_ENSURES(r, cerastes_string(b) && cerastes_string(a) && r == cerastes_strlen(b))
{
  (void)a;
  return my_strlen(b);
}

size_t top(void)
    CERASTES_ENSURES(r, r == 2)
{
  second_fn *f = swapped;  // <- here
  return f("abcd", "ef");
}
