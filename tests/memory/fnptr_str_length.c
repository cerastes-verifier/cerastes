// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a length callback whose `ensures` speaks of `cerastes_strlen`; the caller of a local buffer learns the length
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
  CERASTES_CHECK(n == 3);
  return n;
}
