// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 19d (S16, question 763): the loop's value place of `*x` is apart by receiver from the member of `p` only where `p` is not null (`p != null ==> x != loc(member(p, k), 0)`), so a structure pointer that may be null at the loop's entry does not turn the place off
// Was negative/heap_loop_null_root_receiver_false_alarm.c (a false `permission` at the write of `*x`, pre-registered from S11 session 1's il-analyst-b-report-1.md and record 0065 item 19b); re-expected by S16 (flip F1)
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
  struct pair *p = NULL;
  if (c == 1) {
    p = (struct pair *)calloc(1, sizeof(struct pair));
  }
  int *x = (int *)malloc(sizeof(int));
  if (x == NULL) {
    free(p);
    return;
  }
  *x = 0;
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
