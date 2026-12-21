// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 1, 5: types that differ in arity, in parameter and result types and by an enumeration are separate types with their own dispatchers
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

enum color { RED, GREEN, BLUE };

long long widen(long long x, unsigned n)
{
  (void)n;
  return x;
}

char echo(char c)
{
  return c;
}

int zero(void)
{
  return 0;
}

int rank(enum color c)
{
  return c == RED ? 0 : 1;
}

int use(int x)
    CERASTES_REQUIRES(0 <= x && x < 1000)
{
  long long (*w)(long long, unsigned) = widen;
  char (*e)(char) = echo;
  int (*z)(void) = zero;
  int (*k)(enum color) = rank;
  long long a = w(x + 1, 0U);
  char c = e('a');
  int d = z();
  int f = k(GREEN);
  return a == 0 && c == 'a' && d == 0 && f == 0;
}
