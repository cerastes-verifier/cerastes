// expect: error permission @ L29
// expect: error permission @ L47
// mode: c23, c++20
// twin: tests/memory/const_mem_loop_owns_nested.c
// Pins: a store into the `const` member of a member structure, and into `id` from the inner loop of a loop in a loop
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

struct outer {
  struct item in;
  int n;
};

static void of_nested(int n)
    CERASTES_REQUIRES(0 <= n && n <= 10)
{
  struct outer a = {{1, 0}, 0};
  struct outer *c = &a;
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*c) && c == &a && 0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *(int *)&c->in.id = i;  // <- here
    i++;
  }
}

static void of_loops(int n)
    CERASTES_REQUIRES(0 <= n && n <= 10)
{
  struct item a = {1, 0};
  struct item *c = &a;
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*c) && c == &a && 0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    int j = 0;
    CERASTES_INVARIANT(cerastes_owns(*c) && c == &a && 0 <= j && j <= n && 0 <= i && i < n)
    CERASTES_DECREASES(n - j)
    while (j < n) {
      *(int *)&c->id = j;  // <- here
      j++;
    }
    i++;
  }
}

int main(void)
{
  of_nested(3);
  of_loops(3);
  return 0;
}
