// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 19b, the workaround of the receiver false alarm that item 19d lifted (the program is now heap_loop_null_root_receiver.c): the structure pointer declared after the `int` pointer (its early `free(p)` goes, `p` not being declared there yet)
// Pre-registered from S11 session 1's orchestrator message after Audit B, before any run of this file
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct pair {
  int a;
  int b;
};

void f(int c)
    CERASTES_REQUIRES(0 <= c && c <= 1)
{
  int *x = (int *)malloc(sizeof(int));
  if (x == NULL) {
    return;
  }
  *x = 0;
  struct pair *p = NULL;
  if (c == 1) {
    p = (struct pair *)calloc(1, sizeof(struct pair));
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (p != NULL) {
      p->a = i;
    }
    *x = i;
    i += 1;
  }
  free(x);
  free(p);
}
