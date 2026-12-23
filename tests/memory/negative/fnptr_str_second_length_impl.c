// expect: error function-type:postcondition @ L44
// mode: c23, c++20
// twin: tests/memory/fnptr_str_second_length.c
// Pins: an implementer that answers with the first string's length where the type says the second's: the branch of the dispatcher must not confuse the two ghost lengths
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

static size_t second(const char *a, const char *b)
    CERASTES_REQUIRES(cerastes_string(a) && cerastes_string(b))
    CERASTES_ENSURES(r, cerastes_string(a) && cerastes_string(b) && r == cerastes_strlen(a))
{
  (void)b;
  return my_strlen(a);
}

size_t ask(second_fn *f, const char *x, const char *y)
    CERASTES_REQUIRES(f != NULL && cerastes_string(x) && cerastes_string(y))
    CERASTES_ENSURES(r, cerastes_string(x) && cerastes_string(y) && r == cerastes_strlen(y))
{
  return f(x, y);
}

size_t top(void)
    CERASTES_ENSURES(r, r == 2)
{
  return ask(second, "abcd", "ef");  // <- here
}
