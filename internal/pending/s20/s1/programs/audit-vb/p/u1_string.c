#include <cerastes.h>
#include <stddef.h>
#include <stdbool.h>
struct C { char c; char d; };
struct X { int m[2][3]; int n; };
struct M { int m[3]; int n; };
struct P { int x; int y; };
size_t length(const char *s) CERASTES_REQUIRES(cerastes_string(s)) CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s));

// by a string atom only
size_t by_string(void) CERASTES_ENSURES(r, r == 3)
{
  char w[4] = {'a', 'b', 'c', 0};
  struct C s = {0, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { s.c = 'x'; i = i + 1; }
  return length(w);
}
