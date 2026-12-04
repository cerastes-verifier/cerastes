// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 items 7 to 9 over a pointer to STRUCTURES (new in session 3; it is the replacement of the three lifted rows of range_struct_reject_later.c: L26 `owns_range(&p[1], n)`, L33 `owns(p[1])`, L45 `&p[1] != p`; session 2's ptr_spec_elem_atom_struct.c is merged in): a range over structures based at offset 1 (`first_x` spells it `owns_range(p + 1, n)`, `set_first_y` spells it `owns_range(&p[1], n)`, the spelling of the lifted row L26: the callee reads and writes the members of its first element, the caller lends [1, 3) of its [0, m)), the element atom as a range over ONE structure (the whole element is owned and its members are read and written through it: `owns(p[i].x)` of ONE member is rejected, its own pin) (the value form over structures, `r == &p[i]` and `&p[1] != p`, moved to ptr_spec_struct_values.c with audit round C-a's finding 6: whether it is built waits on the orchestrator; L45's lifted row `&p[1] != p` is replaced by THAT file)
// Pre-registered from record 0065 items 8 and 9 and record 0064 item 7 (Part C), before any run: verifies. UNSURE: the whole file is the first run's of a range at an offset over structures (no spike: S52 (a) was over int)
#include <cerastes.h>

struct P {
  int x;
  int y;
};

int first_x(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && 1 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p + 1, n) && r == p[1].x)
{
  (void)n;
  return p[1].x;
}

void set_first_y(struct P *p, int n, int v)
    CERASTES_REQUIRES(cerastes_owns_range(&p[1], n) && 1 <= n)
    CERASTES_ENSURES(cerastes_owns_range(&p[1], n) && p[1].y == v)
{
  (void)n;
  p[1].y = v;
}

int use_range(struct P *q, int m)
    CERASTES_REQUIRES(cerastes_owns_range(q, m) && 3 <= m)
    CERASTES_ENSURES(r, cerastes_owns_range(q, m) && r == q[1].x)
{
  (void)m;
  set_first_y(q, 2, 9);
  return first_x(q, 2);
}

int get_x(struct P *p, int i)
    CERASTES_REQUIRES(cerastes_owns(p[i]) && 0 <= i)
    CERASTES_ENSURES(r, cerastes_owns(p[i]) && r == p[i].x)
{
  return p[i].x;
}

void set_y(struct P *p, int i, int v)
    CERASTES_REQUIRES(cerastes_owns(p[i]) && 0 <= i)
    CERASTES_ENSURES(cerastes_owns(p[i]) && p[i].y == v)
{
  p[i].y = v;
}

int use_elem(struct P *q, int n)
    CERASTES_REQUIRES(cerastes_owns_range(q, n) && 2 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(q, n))
{
  (void)n;
  set_y(q, 1, 9);
  return get_x(q, 1);
}
