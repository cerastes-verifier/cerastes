// expect: error out-of-bounds @ L91
// mode: c23, c++20
// twin: tests/memory/fnptr_str_compare_roots.c
// Pins: after the terminator was overwritten the array is no string (UNSURE: the second call's row)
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

typedef int compare_fn(const char *a, const char *b)
    CERASTES_REQUIRES(cerastes_string(a) && cerastes_string(b))
    CERASTES_ENSURES(r, cerastes_string(a) && cerastes_string(b) && 0 <= r && r <= 1);

static int first_diff(const char *a, const char *b)
    CERASTES_REQUIRES(cerastes_string(a) && cerastes_string(b))
    CERASTES_ENSURES(r, cerastes_string(a) && cerastes_string(b) && 0 <= r && r <= 1)
{
  size_t i = 0;
  CERASTES_INVARIANT(i <= cerastes_strlen(a) && i <= cerastes_strlen(b))
  CERASTES_DECREASES(cerastes_strlen(a) - i)
  while (a[i] != 0 && a[i] == b[i]) {
    i++;
  }
  return a[i] == b[i] ? 0 : 1;
}

static int longer(const char *a, const char *b)
    CERASTES_REQUIRES(cerastes_string(a) && cerastes_string(b))
    CERASTES_ENSURES(r, cerastes_string(a) && cerastes_string(b) && 0 <= r && r <= 1)
{
  return my_strlen(a) > my_strlen(b) ? 1 : 0;
}

int with_literals(compare_fn *f)
    CERASTES_REQUIRES(f != NULL)
    CERASTES_ENSURES(r, 0 <= r && r <= 1)
{
  return f("ab", "cd");
}

int with_params(compare_fn *f, const char *x, const char *y)
    CERASTES_REQUIRES(f != NULL && cerastes_string(x) && cerastes_string(y))
    CERASTES_ENSURES(r, cerastes_string(x) && cerastes_string(y) && 0 <= r && r <= 1)
{
  return f(x, y);
}

int with_offset(compare_fn *f, const char *x, size_t i)
    CERASTES_REQUIRES(f != NULL && cerastes_string(x) && i <= cerastes_strlen(x))
    CERASTES_ENSURES(r, cerastes_string(x) && 0 <= r && r <= 1)
{
  return f(x + i, x);
}

int with_buffer(compare_fn *f)
    CERASTES_REQUIRES(f != NULL)
    CERASTES_ENSURES(r, 0 <= r && r <= 1)
{
  char buf[4] = "abc";
  return f(buf, "abc");
}

int with_pointer_local(compare_fn *f)
    CERASTES_REQUIRES(f != NULL)
    CERASTES_ENSURES(r, 0 <= r && r <= 1)
{
  char y[8] = "abd";
  const char *p = y;
  return f("abc", p);
}

int with_same(compare_fn *f)
    CERASTES_REQUIRES(f != NULL)
    CERASTES_ENSURES(r, 0 <= r && r <= 1)
{
  char x[4] = "abc";
  int r = f(x, x);
  x[3] = 'z';
  r = f(x, x);  // <- here
  return r;
}

int use(void)
{
  int a = with_literals(first_diff);
  int b = with_buffer(longer);
  return a + b;
}
