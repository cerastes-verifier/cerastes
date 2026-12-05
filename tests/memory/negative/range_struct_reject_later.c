// (the row of L26 left with Flips C: Part C lifts a range at an offset, record 0065 item 8)
// (the row of L33 left with Flips C: Part C lifts an atom on one element, record 0065 item 9)
// expect: rejected cerastes-unsupported_annotation @ L39
// (the row of L45 left with Flips C: the value form of &p[e] over a pointer to structures is built, question 530, record 0065 item 7)
// expect: rejected cerastes-unsupported_annotation @ L58
// expect: rejected cerastes-unsupported_annotation @ L67
// expect: rejected cerastes-unsupported_annotation @ L74
// mode: c23, c++20
// twin: tests/memory/range_struct_owns.c
// Pins: 0064 item 1's rows that stay rejected for structures: a range at an offset (owns_range(&p[1], n); lifted by M4.5e2's Part C, record 0065 item 8: its row, L26, leaves with Flips C), an atom on one element (owns(p[1]) lifted by Part C, item 9, row L33 leaves with Flips C; owns(p[1].x) stays rejected, M8: an atom on a member of an element, item 1), &p[e] in a contract (item 7: lifted for the value form over a pointer to structures only if question 530's lift is built, else refused with a text that names it, M8 (item 7's bullet on finding 6): row L45 leaves with Flips C, the lift of question 530 being built; the tag is that of range_reject_address_in_contract.c), a range atom in a loop invariant (record 0065 item 14's range atom written in a loop invariant: rejected and listed in M8 by item 1's amendment; M4.5e2 closed without it), a range over a result (M8, item 1), and a range whose element structure has an owning member (M4.8). One row per function, at the clause; the tags are those of the scalar pins of the same rules (array_reject_element_atom.c, range_reject_base_result.c, range_reject_range_in_invariant.c), to confirm at the first run
// Pre-registered from record 0064 item 1 (Part C1), before any run: rejected
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

struct buf {
  int *data CERASTES_OWNING;
  int n;
};

void base_part(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(&p[1], n))
{
  (void)p;
  (void)n;
}

void elem_atom(struct P *p)
    CERASTES_REQUIRES(cerastes_owns(p[1]))
{
  (void)p;
}

void leaf_atom(struct P *p)
    CERASTES_REQUIRES(cerastes_owns(p[1].x))  // <- here
{
  (void)p;
}

int address_in_contract(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 1 && &p[1] != p)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  (void)p;
  (void)n;
  return 0;
}

int atom_in_invariant(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns(*p) && n >= 0)
    CERASTES_ENSURES(r, cerastes_owns(*p))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_owns_range(p, 1))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i = i + 1;
  }
  return 0;
}

struct P *over_result(int n)
    CERASTES_ENSURES(r, cerastes_owns_range(r, n))  // <- here
{
  (void)n;
  return NULL;
}

void owning_member(struct buf *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n))  // <- here
{
  (void)p;
  (void)n;
}
