// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 6 (iii): a range parameter of the caller's contract, with and without an offset: the zero is the ground term buf[m - 1] == 0 (S61 (a) rp); strlen(buf + 1) is strlen(buf) - 1 when buf[0] is not zero; a caller from a local array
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

size_t rp(const char *buf, size_t m)
    CERASTES_REQUIRES(cerastes_reads_range(buf, m) && 2 <= m && buf[m - 1] == 0)
    CERASTES_ENSURES(r, cerastes_reads_range(buf, m) && r <= m - 1)
{
  (void)m;
  size_t a = my_strlen(buf);
  size_t b = my_strlen(buf + 1);
  CERASTES_CHECK(a == 0 || b + 1 == a);
  (void)b;
  return a;
}

size_t use(void)
    CERASTES_ENSURES(r, r <= 3)
{
  char buf[4] = "abc";
  return rp(buf, 4);
}
