// The program of scripts/testdata/part_s/str_calls.vpr (the emitter's text, C23, M4.6 session 3): string calls that share a full expression with another call (audit BL2, should-fix 2)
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

size_t two(void)
    CERASTES_ENSURES(r, r == 2)
{
  return 2;
}

void nop(void)
{
}

size_t call_then_len(void)
{
  char b[4] = "abc";
  return (size_t)two() + my_strlen(b);
}

size_t len_then_len(void)
{
  char b[4] = "abc";
  char d[3] = "ab";
  return my_strlen(b) + my_strlen(d);
}

size_t own_then_own(const char *s, const char *t)
    CERASTES_REQUIRES(cerastes_string(s) && cerastes_string(t))
{
  return my_strlen(s) + my_strlen(t);
}

size_t void_call_then_len(void)
{
  char b[4] = "abc";
  return ((nop(), (size_t)1)) + my_strlen(b);
}

size_t len_two_len_two(void)
{
  char b[4] = "abc";
  char d[3] = "ab";
  return my_strlen(b) + (size_t)two() + my_strlen(d) + (size_t)two();
}
