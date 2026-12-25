// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 2: `const` arrays of integers, of characters (from a string) and of function pointers, frozen after the last initializer store, lent under `reads_range` and as a string argument, then read at an index
// Pre-registered from record 0078 item 2 (Part L), before any run: verified in both modes
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}

static int first(const int *a, int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && r == a[0])
{
  (void)n;
  return a[0];
}

static size_t length(const char *s)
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

static int run_at(unop const *t, int n, int i, int x)
    CERASTES_REQUIRES(cerastes_reads_range(t, n) && 0 <= i && i < n)
    CERASTES_ENSURES(cerastes_reads_range(t, n))
{
  (void)n;
  if (t[i] != NULL) {
    return t[i](x);
  }
  return x;
}

int use(int x)
    CERASTES_ENSURES(r, r == 4)
{
  const int a[3] = {1, 2, 3};
  const char s[] = "abc";
  unop const t[2] = {inc, dec};
  int f = first(a, 3);
  size_t n = length(s);
  (void)run_at(t, 2, 1, x);
  int z = 0;
  unop g = t[z];
  CERASTES_CHECK(a[2] == 3 && s[1] == 98 && s[3] == 0 && g == inc);
  CERASTES_CHECK(n == 3);
  // `g` is compared here: in C++ the front end does not count `(void)g` as a use
  return f + (int)n + (g == NULL ? 1 : 0);
}
