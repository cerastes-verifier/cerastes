// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 6 (iii) with offsets, the ghost the first zero at or after the offset (Audit B): a zero before the offset is not used (buf + 2 of {a,0,c,d,e,0} is 3), an array holding two strings (the first is 2, the second from index 3 is 2), &buf[2], buf + 5 at a zero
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

size_t zero_before_offset(void)
    CERASTES_ENSURES(r, r == 3)
{
  char buf[6] = {'a', 0, 'c', 'd', 'e', 0};
  return my_strlen(buf + 2);
}

size_t first_of_two(void)
    CERASTES_ENSURES(r, r == 1)
{
  char buf[6] = {'a', 0, 'c', 'd', 'e', 0};
  return my_strlen(buf);
}

size_t addr_form(void)
    CERASTES_ENSURES(r, r == 3)
{
  char buf[6] = {'a', 0, 'c', 'd', 'e', 0};
  return my_strlen(&buf[2]);
}

size_t at_last_zero(void)
    CERASTES_ENSURES(r, r == 0)
{
  char buf[6] = {'a', 0, 'c', 'd', 'e', 0};
  return my_strlen(buf + 5);
}

size_t two_strings(void)
    CERASTES_ENSURES(r, r == 4)
{
  char two[6] = {'a', 'b', 0, 'c', 'd', 0};
  size_t a = my_strlen(two);
  size_t b = my_strlen(two + 3);
  CERASTES_CHECK(a == 2 && b == 2);
  return a + b;
}
