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

// stores at the terminator through an alias on one path only
void term_path_bad(char *s, int c)
    CERASTES_REQUIRES(cerastes_owns_string(s))
    CERASTES_ENSURES(cerastes_owns_string(s))
{
  size_t n = my_strlen(s);
  if (c > 10) {
    char *q = s + n;
    *q = 'x';
    return;
  }
}
void term_restore_ok(char *s)
    CERASTES_REQUIRES(cerastes_owns_string(s))
    CERASTES_ENSURES(cerastes_owns_string(s))
{
  size_t n = my_strlen(s);
  s[n] = 'x';
  s[n] = 0;
}
// stores past the terminator
void past_bad(char *s)
    CERASTES_REQUIRES(cerastes_owns_string(s))
    CERASTES_ENSURES(cerastes_owns_string(s))
{
  size_t n = my_strlen(s);
  s[n + 1] = 0;
}
// a zero before the terminator
void early_zero_bad(char *s)
    CERASTES_REQUIRES(cerastes_owns_string(s))
    CERASTES_ENSURES(cerastes_owns_string(s))
{
  size_t n = my_strlen(s);
  if (n > 2) {
    s[2] = 0;
  }
}
// the loop writes the terminator too
void fill_bad(char *s)
    CERASTES_REQUIRES(cerastes_owns_string(s))
    CERASTES_ENSURES(cerastes_owns_string(s))
{
  size_t n = my_strlen(s);
  size_t i = 0;
  CERASTES_INVARIANT(i <= n + 1 && n == cerastes_strlen(s))
  CERASTES_DECREASES(n + 1 - i)
  while (i <= n) {
    s[i] = 'z';
    i++;
  }
}
// the loop writes a character it was given, perhaps 0
CERASTES_PURE bool nz(size_t i, const char *s, size_t n)
{
  return !(i < n) || s[i] != 0;
}
void fill_given_bad(char *s, char c)
    CERASTES_REQUIRES(cerastes_owns_string(s))
    CERASTES_ENSURES(cerastes_owns_string(s))
{
  size_t n = my_strlen(s);
  size_t i = 0;
  CERASTES_INVARIANT(i <= n && n == cerastes_strlen(s) && s[n] == 0)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    s[i] = c;
    i++;
  }
}
void fill_given_ok(char *s, char c)
    CERASTES_REQUIRES(cerastes_owns_string(s) && c != 0)
    CERASTES_ENSURES(cerastes_owns_string(s))
{
  size_t n = my_strlen(s);
  size_t i = 0;
  CERASTES_INVARIANT(i <= n && n == cerastes_strlen(s) && s[n] == 0 && cerastes_forall(nz, s, n))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    s[i] = c;
    i++;
  }
}
// a callee with the plain range may write anything; the atom is then promised again
void scramble(char *p, size_t n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  if (n > 0) {
    p[n - 1] = 'q';
  }
}
void lend_range_bad(char *s)
    CERASTES_REQUIRES(cerastes_owns_string(s))
    CERASTES_ENSURES(cerastes_owns_string(s))
{
  size_t n = my_strlen(s);
  scramble(s, n + 1);
}
void lend_range2_bad(char *s)
    CERASTES_REQUIRES(cerastes_owns_string(s))
    CERASTES_ENSURES(cerastes_owns_string(s))
{
  size_t n = my_strlen(s);
  scramble(s, n);
}
int main(void)
{
  return 0;
}

struct s10cell {
  int x;
};

CERASTES_PREDICATE bool s10cell(struct s10cell *c)
{
  return cerastes_owns_block(c);
}

void s10cell_touch(struct s10cell *c)
    CERASTES_REQUIRES(s10cell(c))
    CERASTES_ENSURES(s10cell(c))
{
  CERASTES_UNFOLD(s10cell(c));
  c->x = 1;
  CERASTES_FOLD(s10cell(c));
}
