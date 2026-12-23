// expect: error check @ L45
// mode: c23, c++20
// twin: tests/memory/fnptr_str_length.c
// Pins: a caller that claims another length than the buffer's: the length through the call is exact and the state is not contradictory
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

typedef size_t length_fn(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s));

static size_t count(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s))
{
  return my_strlen(s);
}

size_t measure(length_fn *f, const char *x)
    CERASTES_REQUIRES(f != NULL && cerastes_string(x))
    CERASTES_ENSURES(r, cerastes_string(x) && r == cerastes_strlen(x))
{
  return f(x);
}

size_t top(void)
    CERASTES_ENSURES(r, r == 3)
{
  char buf[4] = "xyz";
  size_t n = measure(count, buf);
  CERASTES_CHECK(n == 4);  // <- here
  return n;
}
