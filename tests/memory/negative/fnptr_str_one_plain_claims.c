// expect: error postcondition @ L40
// mode: c23, c++20
// twin: tests/memory/fnptr_str_one_plain.c
// Pins: a caller that claims a wrong length from the out-parameter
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

typedef void measure_fn(const char *s, size_t *out)
    CERASTES_REQUIRES(cerastes_string(s) && cerastes_owns(*out))
    CERASTES_ENSURES(cerastes_string(s) && cerastes_owns(*out) && *out == cerastes_strlen(s));

static void measure(const char *s, size_t *out)
    CERASTES_REQUIRES(cerastes_string(s) && cerastes_owns(*out))
    CERASTES_ENSURES(cerastes_string(s) && cerastes_owns(*out) && *out == cerastes_strlen(s))
{
  *out = my_strlen(s);
}

size_t top(measure_fn *f)
    CERASTES_REQUIRES(f != NULL)
    CERASTES_ENSURES(r, r == 4)
{
  char buf[4] = "abc";
  size_t n = 0;
  f(buf, &n);
  return n;  // <- here
}

size_t use(void)
    CERASTES_ENSURES(r, r == 4)
{
  return top(measure);
}
