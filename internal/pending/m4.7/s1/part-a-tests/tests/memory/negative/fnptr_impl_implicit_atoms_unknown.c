// expect: error check @ L36
// mode: c23, c++20
// twin: tests/memory/fnptr_impl_implicit_atoms.c
// Pins: record 0076 item 5, 7: the same unit; the caller learns nothing about the result, whichever of the three it is
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static const int table[3] = {1, 2, 3};

int from_table(int i)
{
  return 0 <= i && i < 3 ? table[i] : 0;
}

int from_literal(int i)
{
  const char *s = "ab";
  return i == 0 ? s[0] : s[1];
}

int counted(int i)
{
  static int n = 0;
  if (n < 100) {
    n = n + 1;
  }
  return i < n ? i : n;
}

int run(int (*f)(int), int x)
    CERASTES_REQUIRES(f == from_table || f == from_literal || f == counted)
{
  int r = f(x);
  CERASTES_CHECK(r <= 100);  // <- here
  return r;
}

int use(void)
{
  int a = run(from_table, 1);
  int b = run(from_literal, a);
  return run(counted, b);
}
