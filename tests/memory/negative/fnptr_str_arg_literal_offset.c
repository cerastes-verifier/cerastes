// expect: error postcondition @ L55
// mode: c23, c++20
// twin: tests/memory/fnptr_str_arg_kinds.c
// Pins: a literal plus a constant (written with `+`, which clang warns about, so it stands in this file only): the rest's length verifies, the literal's does not
// Pre-registered from record 0076 item 5, last paragraph, and interface-notes-str.md before any run of the encoder's string half (M4.7 session 4): a prediction
#include <cerastes.h>
#include <stddef.h>

#include <stdlib.h>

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

typedef size_t length_fn(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s));

static const char NAME[] = "two";

size_t of_literal(length_fn *f)
    CERASTES_REQUIRES(f != NULL)
    CERASTES_ENSURES(r, r == 3)
{
  return f("abc");
}

size_t of_literal_offset(length_fn *f)
    CERASTES_REQUIRES(f != NULL)
    CERASTES_ENSURES(r, r == 3)
{
  return f(&"abcd"[1]);
}

size_t of_literal_plus(length_fn *f)
    CERASTES_REQUIRES(f != NULL)
    CERASTES_ENSURES(r, r == 3)
{
  return f("abcd" + 1);
}

size_t of_literal_plus_wrong(length_fn *f)
    CERASTES_REQUIRES(f != NULL)
    CERASTES_ENSURES(r, r == 4)
{
  return f("abcd" + 1);  // <- here
}

size_t of_param(length_fn *f, const char *s)
    CERASTES_REQUIRES(f != NULL && cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s))
{
  return f(s);
}

size_t of_param_offset(length_fn *f, const char *s, size_t i)
    CERASTES_REQUIRES(f != NULL && cerastes_string(s) && i <= cerastes_strlen(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s) - i)
{
  return f(s + i);
}

size_t of_param_element(length_fn *f, const char *s, size_t i)
    CERASTES_REQUIRES(f != NULL && cerastes_string(s) && i <= cerastes_strlen(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s) - i)
{
  return f(&s[i]);
}

size_t of_local(length_fn *f)
    CERASTES_REQUIRES(f != NULL)
    CERASTES_ENSURES(r, r == 3)
{
  char buf[8] = "abc";
  return f(buf);
}

size_t of_walking(length_fn *f)
    CERASTES_REQUIRES(f != NULL)
    CERASTES_ENSURES(r, r == 2)
{
  char buf[4] = "abc";
  const char *p = buf;
  p++;
  return f(p);
}

size_t of_const_array(length_fn *f)
    CERASTES_REQUIRES(f != NULL)
    CERASTES_ENSURES(r, r == 3)
{
  return f(NAME);
}

size_t of_counted(length_fn *f)
    CERASTES_REQUIRES(f != NULL)
    CERASTES_ENSURES(r, r == 0)
{
  char *x = (char *)calloc(4, 1);
  if (x == NULL) {
    return 0;
  }
  size_t n = f(x);
  free(x);
  return n;
}

size_t of_range(length_fn *f, char *s)
    CERASTES_REQUIRES(f != NULL && cerastes_owns_range(s, 4) && s[3] == 0)
    CERASTES_ENSURES(r, cerastes_owns_range(s, 4) && s[3] == 0 && r <= 3)
{
  return f(s);
}
