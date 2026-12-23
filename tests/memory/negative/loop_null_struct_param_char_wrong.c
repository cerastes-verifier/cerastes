// expect: error check @ L29
// mode: c23, c++20
// twin: tests/memory/loop_null_struct_param_char.c
// Pins: 0065 item 19d (S16): a false check after the loop with a `char` cell: the loop writes `*x`, so it does not keep the value it had before the loop
// Pre-registered from record 0065 item 19d and .claude/plans/s16-leak-receiver-lend.md section 3 (lane B), before any run
#include <cerastes.h>
#include <stddef.h>

struct rec {
  char c;
  int n;
};

void f(struct rec *o, char *x, int n)
    CERASTES_REQUIRES((o == NULL || cerastes_owns(*o)) && cerastes_owns(*x) && 1 <= n && n <= 100)
    CERASTES_ENSURES((o == NULL || cerastes_owns(*o)) && cerastes_owns(*x))
{
  *x = 'a';
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (o != NULL) {
      o->c = 'a';
    }
    *x = 'b';
    i++;
  }
  CERASTES_CHECK(*x == 'a');  // <- here
}
