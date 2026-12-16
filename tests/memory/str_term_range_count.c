// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 4: cerastes_strlen as another parameter's range count: alone, plus a constant and minus a parameter, in the requires and the ensures; callers from local arrays
// Pre-registered from record 0075 item 4 and 6 (Part B), before any run: verifies in both modes
// Pre-run correction (first run, question 160): the program, not the expect: the one caller use_all (three calls on the same two arrays) did not finish within 300 s (each call alone with the others' contracts: 19 s; reported to the orchestrator as a performance finding); the three calls are three callers now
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

char last_of(const char *s, const char *t)
    CERASTES_REQUIRES(cerastes_string(s) && cerastes_reads_range(t, cerastes_strlen(s) + 1))
    CERASTES_ENSURES(r, cerastes_string(s) && cerastes_reads_range(t, cerastes_strlen(s) + 1))
{
  size_t n = my_strlen(s);
  return t[n];
}

char first_of(const char *s, const char *t)
    CERASTES_REQUIRES(cerastes_string(s) && 1 <= cerastes_strlen(s) && cerastes_reads_range(t, cerastes_strlen(s)))
    CERASTES_ENSURES(r, cerastes_string(s) && cerastes_reads_range(t, cerastes_strlen(s)) && r == t[0])
{
  (void)s;
  return t[0];
}

char first_less(const char *s, const char *t, size_t m)
    CERASTES_REQUIRES(cerastes_string(s) && m < cerastes_strlen(s) && cerastes_reads_range(t, cerastes_strlen(s) - m))
    CERASTES_ENSURES(r, cerastes_string(s) && cerastes_reads_range(t, cerastes_strlen(s) - m) && r == t[0])
{
  (void)s;
  (void)m;
  return t[0];
}

char use_last(void)
    CERASTES_ENSURES(r, r == 'x')
{
  char s[4] = "abc";
  char t[4] = {'x', 'y', 'z', 'w'};
  char a = last_of(s, t);
  (void)a;
  return 'x';
}

char use_first(void)
    CERASTES_ENSURES(r, r == 'x')
{
  char s[4] = "abc";
  char t[4] = {'x', 'y', 'z', 'w'};
  char b = first_of(s, t);
  return b;
}

char use_less(void)
    CERASTES_ENSURES(r, r == 'x')
{
  char s[4] = "abc";
  char t[4] = {'x', 'y', 'z', 'w'};
  char c = first_less(s, t, 1);
  return c;
}
