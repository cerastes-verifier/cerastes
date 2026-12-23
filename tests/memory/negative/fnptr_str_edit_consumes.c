// expect: error function-type:permission @ L54
// mode: c23, c++20
// twin: tests/memory/fnptr_str_edit.c
// Pins: an implementer that takes the owned string and gives nothing back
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

typedef void edit_fn(char *s)
    CERASTES_REQUIRES(cerastes_owns_string(s))
    CERASTES_ENSURES(cerastes_owns_string(s));

static void first_y(char *s)
    CERASTES_REQUIRES(cerastes_owns_string(s))
    CERASTES_ENSURES(cerastes_owns_string(s))
{
  if (0 < my_strlen(s)) {
    s[0] = 'y';
  }
}

void apply(edit_fn *f, char *s)
    CERASTES_REQUIRES(f != NULL && cerastes_owns_string(s))
    CERASTES_ENSURES(cerastes_owns_string(s))
{
  size_t n = my_strlen(s);
  f(s);
  size_t m = my_strlen(s);
  CERASTES_CHECK(n == m);
  (void)n;
  (void)m;
}

static void eat(char *s)
    CERASTES_REQUIRES(cerastes_owns_string(s))
{
}

int take(void)
{
  edit_fn *f = eat;  // <- here
  return f != NULL;
}

size_t use(void)
    CERASTES_ENSURES(r, r == 3)
{
  char buf[4] = "abc";
  apply(first_y, buf);
  CERASTES_CHECK(buf[3] == 0);
  size_t n = my_strlen(buf);
  CERASTES_CHECK(n == 3);
  return n;
}
