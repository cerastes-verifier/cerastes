// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 9 (S52 (b); session 2's get_set, deref_add and partner_spelled merged): `owns(p[i])` is the range of one element at offset `i`: a setter and a getter on one element with the index a parameter (the pair `owns(p[i])` in the requires against `owns(p[i])` in the ensures verifies), a caller that owns the whole range and lends element 2; the spellings `owns(*(p + 1))` and `reads(*(p + 1))` are the element atom at offset 1 (the reads atom of a const pointee, the element read p[1] in the same clause); `stay` writes the atom as `owns(p[1])` in the requires and as `owns(*(p + 1))` in the ensures (the same element at the same offset: they partner)
// CORRECTED by this instance's desk reading after the second end-to-end probe (question 160; the same program fault as ptr_spec_elem_atom_zero.c): `get_at` owns `p[i]`, so it may write it, and `r == p[i]` alone names the NEW value; `use` claims `r == 5` after `get_at(q, 2)`, which does not follow. `get_at` now ensures `p[i] == cerastes_old(p[i])`. Not run (the file waits on C3's callers).
// Pre-registered from record 0065 items 8 to 10 (Part C), before any run: verifies. UNSURE: `stay`: same_range_offset compares the two offsets by `vir::same_pure_expr` (`1` in a subscript and `1` in an addition are both `int` constants, expected equal)
#include <cerastes.h>

void set_at(int *p, int i, int v)
    CERASTES_REQUIRES(cerastes_owns(p[i]) && 0 <= i)
    CERASTES_ENSURES(cerastes_owns(p[i]) && p[i] == v)
{
  p[i] = v;
}

int get_at(int *p, int i)
    CERASTES_REQUIRES(cerastes_owns(p[i]) && 0 <= i)
    CERASTES_ENSURES(r, cerastes_owns(p[i]) && r == p[i] && p[i] == cerastes_old(p[i]))
{
  return p[i];
}

int use(int *q, int n)
    CERASTES_REQUIRES(cerastes_owns_range(q, n) && 3 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(q, n) && r == 5)
{
  (void)n;
  set_at(q, 2, 5);
  return get_at(q, 2);
}

void put(int *p, int v)
    CERASTES_REQUIRES(cerastes_owns(*(p + 1)))
    CERASTES_ENSURES(cerastes_owns(*(p + 1)) && p[1] == v)
{
  p[1] = v;
}

int peek(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*(p + 1)))
    CERASTES_ENSURES(r, cerastes_reads(*(p + 1)) && r == p[1])
{
  return p[1];
}

int use_spelled(int *q, int n)
    CERASTES_REQUIRES(cerastes_owns_range(q, n) && 2 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(q, n) && r == 4)
{
  (void)n;
  put(q, 4);
  return peek(q);
}

int stay(int *p)
    CERASTES_REQUIRES(cerastes_owns(p[1]))
    CERASTES_ENSURES(r, cerastes_owns(*(p + 1)) && r == 0)
{
  (void)p;
  return 0;
}
