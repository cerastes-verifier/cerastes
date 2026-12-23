// expect: error postcondition @ L38
// mode: c23, c++20
// twin: tests/memory/fnptr_str_second_length.c
// Pins: a caller that claims the first string's length from a type that states the second's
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
    CERASTES_ENSURES(r, cerastes_string(a) && cerastes_string(b) && r == cerastes_strlen(b))
{
  (void)a;
  return my_strlen(b);
}

size_t ask(second_fn *f, const char *x, const char *y)
    CERASTES_REQUIRES(f != NULL && cerastes_string(x) && cerastes_string(y))
    CERASTES_ENSURES(r, cerastes_string(x) && cerastes_string(y) && r == cerastes_strlen(x))
{
  return f(x, y);  // <- here
}

size_t top(void)
    CERASTES_ENSURES(r, r == 4)
{
  return ask(second, "abcd", "ef");
}
