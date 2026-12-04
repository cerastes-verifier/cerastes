// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 7 over a pointer to STRUCTURES (audit round C-a, finding 6): the value form in a contract and in a loop invariant over `struct P *`: `r == &p[i]` and `&p[1] != p` (`addr`, moved here from ptr_spec_offset_struct.c, the replacement of the lifted row range_struct_reject_later.c L45), `r == p + i` (`step`), `p <= r && r < p + n` (`last`) and a loop invariant `q == p + i` over a pointer stepped with `q++` (`seek`). Every function returns a pointer INSIDE the range (i < n; `seek` stops at the last structure): a result one past the last structure is Part X's `permission` row (the twin has it, function `past`; probe 2, report 8). MARKED: WAITS ON THE ORCHESTRATOR: the audit saw check.cpp's old rules of record 0064 ("the element of a pointer to a structure in a contract other than the read of one of its members") refuse the value form over structures in a contract and in an invariant (it works in a `check`); whether it is built, or refused with a text of its own and this file becomes a pin, is being settled
// Pre-registered from audit round C-a (finding 6) and record 0065 item 7, before any run: verifies IF built. UNSURE: all four functions; if the orchestrator settles on REFUSING, the rows are not edited: the file and its twin become one pin file with the refusal's rows (question 160), and ptr_spec_offset_struct.c's other functions stay verified
#include <cerastes.h>

struct P {
  int x;
  int y;
};

struct P *addr(struct P *p, int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= i && i < n && n > 1 && &p[1] != p)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == &p[i])
{
  (void)n;
  return &p[i];
}

struct P *step(struct P *p, int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= i && i < n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p + i)
{
  (void)n;
  return p + i;
}

struct P *last(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 < n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && p <= r && r < p + n)
{
  (void)n;
  return p + (n - 1);
}

struct P *seek(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 < n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p + (n - 1))
{
  struct P *q = p;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n - 1 && q == p + i)
  CERASTES_DECREASES(n - 1 - i)
  while (i + 1 < n) {
    q++;
    i++;
  }
  return q;
}
