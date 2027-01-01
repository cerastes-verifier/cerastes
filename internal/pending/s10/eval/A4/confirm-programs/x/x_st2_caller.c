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

void touch(char *s)
    CERASTES_REQUIRES(cerastes_owns_string(s))
    CERASTES_ENSURES(cerastes_owns_string(s))
{
  if (s[0] != 0) {
    s[0] = 'y';
  }
}
// takes the string and does not give the terminator back
void take(char *s)
    CERASTES_REQUIRES(cerastes_owns_string(s))
{
  s[0] = 'n';
}
// the same buffer twice
void two(char *s, char *t)
    CERASTES_REQUIRES(cerastes_owns_string(s) && cerastes_owns_string(t))
    CERASTES_ENSURES(cerastes_owns_string(s) && cerastes_owns_string(t))
{
  if (t[0] != 0) {
    s[0] = s[0];
    t[0] = 'w';
  }
}
// the caller breaks the terminator after the callee gave the atom back
size_t caller_break_bad(void)
{
  char b[4] = "abc";
  touch(b);
  b[3] = 'x';
  return my_strlen(b);
}
size_t caller_ok(void)
    CERASTES_ENSURES(r, r == 3)
{
  char b[4] = "abc";
  touch(b);
  return my_strlen(b);
}
// the characters are not known after the call
char caller_chars_bad(void)
    CERASTES_ENSURES(r, r == 'a')
{
  char b[4] = "abc";
  touch(b);
  return b[0];
}
// reads past the length
char caller_past_bad(void)
{
  char b[4] = "abc";
  touch(b);
  size_t n = my_strlen(b);
  return b[n + 1];
}
size_t caller_taken_bad(void)
{
  char b[4] = "abc";
  take(b);
  return my_strlen(b);
}
void caller_alias_bad(void)
{
  char b[4] = "abc";
  two(b, b);
}
void caller_overlap_bad(void)
{
  char b[4] = "abc";
  two(b, b + 1);
}
// a literal and a const array go to an owned string
void caller_const_bad(void)
{
  const char b[4] = "abc";
  touch((char *)b);
}
// the callee's length is the one of the offset; a zero stored in front
size_t caller_front_bad(void)
    CERASTES_ENSURES(r, r == 3)
{
  char b[4] = "abc";
  touch(b + 1);
  b[1] = 0;
  return my_strlen(b);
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
