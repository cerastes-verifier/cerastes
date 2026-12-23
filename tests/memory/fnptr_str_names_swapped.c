// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: the implementer names the parameters `b`, `a` where the type names them `a`, `b`: its strings pair by position, so its second parameter `a` is the type's second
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
    CERASTES_ENSURES(r, cerastes_string(b) && cerastes_string(a) && r == cerastes_strlen(a))
{
  (void)b;
  return my_strlen(a);
}

size_t top(void)
    CERASTES_ENSURES(r, r == 2)
{
  second_fn *f = swapped;
  return f("abcd", "ef");
}
