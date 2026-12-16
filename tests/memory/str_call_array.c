// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 6 (iii): callers from a named local array: the encoder supplies the ghost (first zero of the array, str_fz); a longer array with zeros after the terminator, a brace list with an explicit zero, the array written after the call (the share is given back), and a main that uses the result
// Pre-registered from record 0075 item 6 (iii) (Part B), before any run: verifies in both modes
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

size_t from_array(void)
    CERASTES_ENSURES(r, r == 3)
{
  char buf[4] = "abc";
  size_t n = my_strlen(buf);
  buf[0] = 'x';
  return n;
}

size_t from_longer(void)
    CERASTES_ENSURES(r, r == 3)
{
  char buf[8] = "abc";
  return my_strlen(buf);
}

size_t from_list(void)
    CERASTES_ENSURES(r, r == 3)
{
  char buf[4] = {'a', 'b', 'c', 0};
  return my_strlen(buf);
}

int main(void)
{
  size_t n = from_array();
  CERASTES_CHECK(n == 3);
  (void)n;
  return 0;
}
