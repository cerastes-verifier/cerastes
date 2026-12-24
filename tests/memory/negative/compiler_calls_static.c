// expect: rejected cerastes-unsupported_declaration @ L11
// expect: rejected cerastes-unsupported_declaration @ L17
// c-only: in C++ a `calloc` of the global namespace is the library's function and is refused as that (decision 0046 item 6)
// twin: tests/memory/compiler_calls_near.c
// Pins: 0076 item 8, question 838: a `static` function of C stands for the library's in this file's own compiled code.  The
// address of `memmove` leaves `hook`, so clang at -O2 keeps the function, and it compiles the loop of `shift` to a call of it:
// no element moves and the binary returns 1.  The second is a name that vlibc has a contract for: the compilers call
// `calloc` for a `malloc` followed by a `memset`, and a `static` one of a fitting type is the one that they call.
#include <cerastes.h>

static int memmove(int x)  // <- here
    CERASTES_ENSURES(r, r == x)
{
  return x;
}

static int calloc(int x)  // <- here
    CERASTES_ENSURES(r, r == x)
{
  return x;
}

typedef int op(int x);

op* hook(void)
{
  return memmove;
}

static void shift(int* a, int n)
    CERASTES_REQUIRES(1 <= n && n <= 64 && cerastes_owns_range(a, n + 1) && a[1] == 1)
    CERASTES_ENSURES(cerastes_owns_range(a, n + 1) && a[0] == 1)
{
  int k = 0;
  CERASTES_INVARIANT(0 <= k && k <= n && (k != 0 || a[1] == 1) && (k == 0 || a[0] == 1))
  CERASTES_DECREASES(n - k)
  for (; k < n; ++k)
  {
    a[k] = a[k + 1];
  }
}

int main(void)
{
  int a[65] = {0};
  a[1] = 1;
  shift(a, 64);
  CERASTES_CHECK(a[0] == 1);
  return a[0] == 1 && calloc(0) == 0 ? 0 : 1;
}
