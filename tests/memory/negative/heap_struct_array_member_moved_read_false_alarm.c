// expect: error permission @ L32
// expect: error permission @ L32
// expect: error permission @ L32
// expect: error permission @ L59
// mode: c23, c++20
// twin: tests/memory/heap_struct_array_member_moved_read.c
// Pins: F18 (i), the second half, a PIN OF A FALSE ALARM (question 2209, M8): both programs are right, `q->v[0]` is 2 at entry, after every iteration and after the loop. A loop invariant that reads an element of a member array through a pointer that the loop moves between two allocated structures is `permission` ("this loop invariant reads `q->v[0]`, which this loop does not hold"): it fails closed. With the written atom cerastes_owns(*q) it is also reported that the loop does not own `q->a` and `q->v` on entry, with or without the read. Way out: no element read in the invariant, read after the loop (../heap_struct_array_member_moved_read.c)
// Pre-registered (M4.8 session 2) from the outcomes of probes of these two loops, c23 (the first also c++20), before this file's first run: permission, three rows at the first invariant clause, one at the second
#include <cerastes.h>
#include <stdlib.h>

struct s {
  int a;
  int v[2];
};

int with_a_written_atom(void)
{
  struct s *p = (struct s *)malloc(sizeof(struct s));
  if (p == NULL) {
    return 0;
  }
  struct s *r = (struct s *)malloc(sizeof(struct s));
  if (r == NULL) {
    free(p);
    return 0;
  }
  p->v[0] = 2;
  r->v[0] = 2;
  struct s *q = p;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && (q == p || q == r) && cerastes_owns(*q) && q->v[0] == 2)  // <- here
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    q = (q == p) ? r : p;
    i += 1;
  }
  int x = q->v[0];
  free(p);
  free(r);
  return x;
}

int with_no_atom(void)
{
  struct s *p = (struct s *)malloc(sizeof(struct s));
  if (p == NULL) {
    return 0;
  }
  struct s *r = (struct s *)malloc(sizeof(struct s));
  if (r == NULL) {
    free(p);
    return 0;
  }
  p->v[0] = 2;
  r->v[0] = 2;
  struct s *q = p;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && (q == p || q == r) && q->v[0] == 2)  // <- here
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    q = (q == p) ? r : p;
    i += 1;
  }
  int x = q->v[0];
  free(p);
  free(r);
  return x;
}
