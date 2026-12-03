#!/usr/bin/env python3
"""Writes the Part C item 8-10 DRAFT tests under build/m4.5e2/tests-c-draft/{memory,negative}/ and its README rows.
Run once; never run again once the files are in the tree (rule of the session). A row's line is the line carrying `<- here`."""
import os, re, sys
root = '/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s2/build/m4.5e2/tests-c-draft'
files = []   # (path, spec)

def add(name, kind, body, pins, pre, twin=None, rows=None, unsure='', mode='c23, c++20', ext='c'):
    files.append(dict(name=name, kind=kind, body=body.strip('\n'), pins=pins, pre=pre, twin=twin, rows=rows or [], unsure=unsure, mode=mode, ext=ext))

H = '#include <cerastes.h>\n'
HS = '#include <cerastes.h>\n#include <stddef.h>\n'
NONNEG = '''
CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}
'''
SUMTO = '''
CERASTES_PURE long long sum_to(const int *a, int n)
    CERASTES_REQUIRES(0 <= n && cerastes_reads_range(a, n))
    CERASTES_ENSURES(r, -2147483648LL * n <= r && r <= 2147483647LL * n)
    CERASTES_DECREASES(n)
{
  return n == 0 ? 0 : sum_to(a, n - 1) + a[n - 1];
}
'''
NONDEC = '''
CERASTES_PURE bool nondec(int i, const int *a, const int *b, int n)
{
  return !(0 <= i && i < n) || a[i] <= b[i];
}
'''

# ------------------------------------------------------------------ item 8 positives
GETSET1 = '''
int get1(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && 1 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p + 1, n) && r == p[1])
{
  (void)n;
  return p[1];
}

void set1(int *p, int n, int v)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && 1 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p + 1, n) && p[1] == v)
{
  (void)n;
  p[1] = v;
}
'''
add('ptr_spec_range_offset_get_set.c', 'verified', H + GETSET1 + '''
int caller(int *q, int m)
    CERASTES_REQUIRES(cerastes_owns_range(q, m) && 3 <= m)
    CERASTES_ENSURES(r, cerastes_owns_range(q, m) && r == 7)
{
  (void)m;
  set1(q, 2, 7);
  return get1(q, 2);
}
''', "0065 item 8 (S52 (a)): a range at the constant offset 1, `owns_range(p + 1, n)`, with a getter and a setter (the element reads of the ensures are framed by the atom, the accesses pass the bound and permission rows, the range comes back at the same offset) and a caller that owns `owns_range(q, m)` and lends the sub-range [1, 3) to both callees (the derived base is bound to a `Ref` local first, as today)",
    'verifies. UNSURE: nothing in the record (it is the S52 (a) program, which verified in the spike); gate-dependent: until Part C is joined the encoder says "no lowering yet"')

add('ptr_spec_range_offset_var.c', 'verified', H + '''
int at_addr(int *p, int k, int n)
    CERASTES_REQUIRES(cerastes_owns_range(&p[k], n) && 0 <= k && 1 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(&p[k], n) && r == p[k])
{
  (void)n;
  return p[k];
}

int at_add(int *p, int k, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + k, n) && 0 <= k && 1 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p + k, n) && r == p[k])
{
  (void)n;
  return p[k];
}

int use(int *q, int m)
    CERASTES_REQUIRES(cerastes_owns_range(q, m) && 4 <= m)
    CERASTES_ENSURES(cerastes_owns_range(q, m))
{
  (void)m;
  (void)at_addr(q, 2, 2);
  return at_add(q, 2, 2);
}
''', "0065 item 8: the offset is a parameter `k` (held to the count's rule), spelled `&p[k]` and `p + k`; `0 <= k` is stated (the shape line's `0 <= k`); the caller lends [2, 4) of its [0, m)",
    "verifies. UNSURE: whether the second call after a call that returned the sub-range at offset 2 sees it again (it is the call-return framing the spike S52 (a) checked once)")

add('ptr_spec_reads_range_offset.c', 'verified', H + '''
int second(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p + 1, n) && 1 <= n)
    CERASTES_ENSURES(r, cerastes_reads_range(p + 1, n) && r == p[1])
{
  (void)n;
  return p[1];
}

int use(const int *q, int m)
    CERASTES_REQUIRES(cerastes_reads_range(q, m) && 2 <= m)
    CERASTES_ENSURES(r, cerastes_reads_range(q, m) && r == q[1])
{
  (void)m;
  return second(q, 1);
}
''', "0065 item 8: `reads_range(p + 1, n)` of a `const` pointee, the caller's `reads_range(q, m)` lends the one-element sub-range at offset 1 and its value is observed",
    'verifies')

add('ptr_spec_range_offset_zero.c', 'verified', H + '''
int same(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + 0, n))
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == n)
{
  (void)p;
  return n;
}

int same_addr(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(&p[0], n))
    CERASTES_ENSURES(r, cerastes_owns_range(p + 0, n) && r == n)
{
  (void)p;
  return n;
}
''', "0065 item 8 and edg-backend report 5 (probes r11, o02): an absent offset is zero, so `p + 0`, `&p[0]` and `p` are the same atom and partner each other",
    'verifies once the lowering reads a zero offset as no offset. UNSURE: the encoder accepts the pair (same_range_offset: an absent offset is zero); whether the lowering does is the il-analyst\'s sub-step; if not, this file is the pin of the refusal and its row becomes a `rejected`')

# ------------------------------------------------------------------ item 9 positives
add('ptr_spec_elem_atom_get_set.c', 'verified', H + '''
void set_at(int *p, int i, int v)
    CERASTES_REQUIRES(cerastes_owns(p[i]) && 0 <= i)
    CERASTES_ENSURES(cerastes_owns(p[i]) && p[i] == v)
{
  p[i] = v;
}

int get_at(int *p, int i)
    CERASTES_REQUIRES(cerastes_owns(p[i]) && 0 <= i)
    CERASTES_ENSURES(r, cerastes_owns(p[i]) && r == p[i])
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
''', "0065 item 9 (S52 (b)): `owns(p[i])` is the range of one element at offset `i`: a setter and a getter on one element with the index a parameter, and a caller that owns the whole range and lends element 2",
    'verifies')

add('ptr_spec_elem_atom_deref_add.c', 'verified', H + '''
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

int use(int *q, int n)
    CERASTES_REQUIRES(cerastes_owns_range(q, n) && 2 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(q, n) && r == 4)
{
  (void)n;
  put(q, 4);
  return peek(q);
}
''', "0065 item 9: the spellings `owns(*(p + 1))` and `reads(*(p + 1))` (the dereference of an offset pointer) are the element atom at offset 1; the reads atom of a `const` pointee; the element read `p[1]` in the same clause",
    'verifies')

add('ptr_spec_elem_atom_struct.c', 'verified', H + '''
struct P {
  int x;
  int y;
};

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

int use(struct P *q, int n)
    CERASTES_REQUIRES(cerastes_owns_range(q, n) && 2 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(q, n))
{
  (void)n;
  set_y(q, 1, 9);
  return get_x(q, 1);
}
''', "0065 item 9 (record 0064 item 7): for a pointer to structures the element atom is a range over ONE structure: the whole element `p[i]` is owned, members are read and written through it (`owns(p[i].x)` of ONE member is rejected, M8: its own pin)",
    'verifies')

add('ptr_spec_elem_atom_partner_spelled.c', 'verified', H + '''
int stay(int *p)
    CERASTES_REQUIRES(cerastes_owns(p[1]))
    CERASTES_ENSURES(r, cerastes_owns(*(p + 1)) && r == 0)
{
  (void)p;
  return 0;
}
''', "0065 items 8 and 9: the requires atom `owns(p[1])` and the ensures atom `owns(*(p + 1))` are the same element at the same offset, spelled two ways, so they partner",
    'verifies. UNSURE: same_range_offset compares the two offsets by `vir::same_pure_expr` (`1` in a subscript and `1` in an addition are both `int` constants, expected equal; report 5 section 6 Q5 is about the `long` count of the element atom against a written count `1`, not this)')

# ------------------------------------------------------------------ item 10 positives
add('ptr_spec_forall_offset_args.c', 'verified', H + NONNEG + '''
int second(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 1 < n && cerastes_forall(nonneg, p + 1, n - 1))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r >= 0)
{
  (void)n;
  return p[1];
}

int second_addr(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 1 < n && cerastes_forall(nonneg, &p[1], n - 1))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r >= 0)
{
  (void)n;
  return p[1];
}

int caller(void)
    CERASTES_ENSURES(r, r >= 0)
{
  int a[3] = {-1, 2, 3};
  (void)second(a, 3);
  return second_addr(a, 3);
}
''', "0065 item 10 (S52 (e)): a quantifier over `p + 1` and over `&p[1]` as the pointer argument in a requires: the read class's base is the root and the offset joins the index (element 0 is NOT covered: the caller's `a[0]` is negative and the call verifies, which an offset dropped from the index would refuse); the callee reads `p[1]`, the first covered element",
    'verifies')

add('ptr_spec_forall_offset_check.c', 'verified', H + NONNEG + '''
int use(void)
    CERASTES_ENSURES(r, r == 0)
{
  int a[4] = {-1, 2, 3, 4};
  int *q = a;
  CERASTES_CHECK(cerastes_forall(nonneg, &a[1], 3));
  CERASTES_CHECK(cerastes_forall(nonneg, a + 1, 3));
  CERASTES_CHECK(cerastes_forall(nonneg, q + 1, 3));
  (void)q;
  return a[0] + 1;
}
''', "0065 item 10: `&a[c]`, `a + c` over a named local array and `q + c` over a pointer variable that is not address-taken, as the pointer argument of a quantifier in a `check` (the quantified rows: the bound row, the marked row, the flag row, then the fact)",
    'verifies. UNSURE: the pointer-variable base `q + 1` (probe a08: built by the encoder, refused by the checker\'s old text until C2 lifts it)')

add('ptr_spec_apply_offset_check.c', 'verified', H + SUMTO + '''
int use(void)
{
  int a[3] = {1, 2, 3};
  CERASTES_CHECK(sum_to(a + 1, 1) == 2);
  CERASTES_CHECK(sum_to(&a[2], 1) == 3);
  CERASTES_CHECK(sum_to(a + 1, 2) == sum_to(a + 1, 2));
  return a[0];
}
''', "0065 item 10: a `pure` function that reads through its pointer argument, applied at `a + 1` and `&a[2]` in a check: the read class's interval moves with the offset (`sum_to(a + 1, 1)` is a[1], not a[0])",
    'verifies (the sums of one element, like pure_check_local_array.c; the two-element sum is only compared with itself)')

add('ptr_spec_apply_offset_nonread.c', 'verified', H + '''
CERASTES_PURE int id(const int *p, int n)
{
  (void)p;
  return n;
}

int use(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 3 && id(p + 1, n) == n)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == n)
{
  return n;
}
''', "0065 items 7 and 10 (probe a28): `p + 1` as the argument of a pure application whose callee does not read through it is the value form of item 7: the null and bound rows of `f__wf` (an address one past the end is allowed) and no read class",
    'verifies. UNSURE: today it reaches the checker\'s "the address `p + 1` of an array element in an annotation is not accepted yet" (the il-analyst\'s C2 lifts it)')

add('ptr_spec_forall_two_args_one_root.c', 'verified', H + NONDEC + '''
int f01(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 2 <= n && cerastes_forall(nondec, p, p + 1, n - 1))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == 1)
{
  (void)n;
  return p[0] <= p[1] ? 1 : 0;
}

int f12(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(nondec, p, p + 1, n - 1))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == 1)
{
  (void)n;
  return p[1] <= p[2] ? 1 : 0;
}

int use_sorted(void)
    CERASTES_ENSURES(r, r == 1)
{
  int a[3] = {1, 2, 3};
  return f12(a, 3);
}
''', "0065 item 10 (S52 (e), the rule it adds): TWO pointer arguments over one root (`forall(nondec, p, p + 1, n - 1)`: the array is sorted): the tie between the two read classes' slots, `q1 == offset_of(p) + c1 + (q0 - offset_of(p) - c0)`, is what lets `f12` conclude `p[1] <= p[2]` (class 0's slot 1 is class 1's slot 0 shifted: the second class's index 1 is element 2); with the second offset dropped from the tie a false claim verifies (two spike mutants)",
    'verifies. UNSURE: only that the gate-open build reaches the lowering (probe a05: the checker\'s old text refused it)')

# ------------------------------------------------------------------ semantic negatives
add('ptr_spec_range_offset_caller_short_wrong.c', 'error', H + GETSET1 + '''
int caller(int *q, int m)
    CERASTES_REQUIRES(cerastes_owns_range(q, m) && 3 <= m)
    CERASTES_ENSURES(r, cerastes_owns_range(q, m))
{
  (void)m;
  set1(q, 3, 7);  // <- here
  return 0;
}
''', "0065 item 8: the caller owns [0, m) with m >= 3 and lends [1, 4) to `set1` (n = 3 at offset 1): element 3 is outside what it holds, so the call needs a permission the caller does not hold (off by one in the callee's range at its offset)",
    "one permission at the call (\"calls `set1`, which needs to own `q[3]`...\")", rows=[['permission']], twin='tests/memory/ptr_spec_range_offset_get_set.c',
    unsure='one error or more at the call (the bound row may add one)')

add('ptr_spec_range_offset_read_below_wrong.c', 'error', H + '''
int below(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && 1 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p + 1, n))
{
  (void)n;
  return p[0];  // <- here
}
''', "0065 item 8 (S52 (a)): a read at `p[0]`, just BELOW the range based at `p + 1`: with the room stated by the constant offset 1 (`offset_of(p) >= 0`) the bound row holds and only the permission row fails: ONE permission at the read (a read just outside an offset range draws two rows unless the test states room)",
    'one permission at the read', rows=[['permission']], twin='tests/memory/ptr_spec_range_offset_get_set.c',
    unsure='one error: if the bound row also fails the first run shows an `out-of-bounds` at the same line; question 160 then adds that row')

add('ptr_spec_range_offset_value_wrong.c', 'error', H + '''
int wrong(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && 2 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p + 1, n) && r == p[1])
{
  (void)n;
  return p[2];  // <- here
}
''', "0065 item 8: the ensures observes element 1 (the range's first) but the body returns element 2: the ensures atom's read framing is at the offset, so a postcondition about `p[1]` is checked, not assumed",
    'one postcondition at the return', rows=[['postcondition']], twin='tests/memory/ptr_spec_range_offset_get_set.c')

add('ptr_spec_range_offset_write_wrong.c', 'error', H + '''
void wrong(int *p, int n, int v)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && 2 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p + 1, n) && p[1] == v)
{
  (void)n;
  p[2] = v;
}  // <- here
''', "0065 item 8: the body writes element 2 but the ensures says element 1 holds `v` (the write is at the offset range's second slot)",
    'one postcondition at the closing brace', rows=[['postcondition']], twin='tests/memory/ptr_spec_range_offset_get_set.c')

add('ptr_spec_elem_atom_caller_wrong.c', 'error', H + '''
void set_at(int *p, int i, int v)
    CERASTES_REQUIRES(cerastes_owns(p[i]) && 0 <= i)
    CERASTES_ENSURES(cerastes_owns(p[i]) && p[i] == v)
{
  p[i] = v;
}

int use(int *q, int n)
    CERASTES_REQUIRES(cerastes_owns_range(q, n) && 3 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(q, n))
{
  set_at(q, n, 5);  // <- here
  return 0;
}
''', "0065 item 9: the caller owns [0, n) and lends element n, one past its range, to a callee whose element atom is `owns(p[i])`",
    'one permission at the call', rows=[['permission']], twin='tests/memory/ptr_spec_elem_atom_get_set.c',
    unsure='one or two errors at the call (a bound row may add `out-of-bounds`)')

add('ptr_spec_elem_atom_value_wrong.c', 'error', H + '''
void set_at(int *p, int i, int v)
    CERASTES_REQUIRES(cerastes_owns(p[i]) && 0 <= i)
    CERASTES_ENSURES(cerastes_owns(p[i]) && p[i] == 0)
{
  p[i] = v;
}  // <- here
''', "0065 item 9: the element atom's value is observed in the ensures: the body stores `v` but the ensures says 0",
    'one postcondition at the closing brace', rows=[['postcondition']], twin='tests/memory/ptr_spec_elem_atom_get_set.c')

add('ptr_spec_elem_atom_other_element_wrong.c', 'error', H + '''
int prev(int *p, int i)
    CERASTES_REQUIRES(cerastes_owns(p[i]) && 1 <= i)
    CERASTES_ENSURES(r, cerastes_owns(p[i]))
{
  return p[i - 1];  // <- here
}
''', "0065 item 9: the atom is ONE element: reading its neighbour `p[i - 1]` (the room is stated: `1 <= i`, so the bound row holds) needs a permission the function does not hold",
    'one permission at the read', rows=[['permission']], twin='tests/memory/ptr_spec_elem_atom_get_set.c',
    unsure='one error (bound row holds by `1 <= i` and `offset_of(p) >= 0`)')

add('ptr_spec_forall_offset_index_wrong.c', 'error', H + NONNEG + '''
int zeroth(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 1 < n && cerastes_forall(nonneg, p + 1, n - 1))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r >= 0)
{
  (void)n;
  return p[0];  // <- here
}
''', "0065 item 10: the quantifier covers elements 1..n-1 only (`p + 1`): the body reads `p[0]`, which it does not cover, so `r >= 0` is not proved: with the base's offset dropped from the index the quantifier would cover element 0 and a false postcondition would verify",
    'one postcondition at the return', rows=[['postcondition']], twin='tests/memory/ptr_spec_forall_offset_args.c')

add('ptr_spec_forall_offset_caller_wrong.c', 'error', H + NONNEG + '''
int second(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 1 < n && cerastes_forall(nonneg, p + 1, n - 1))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r >= 0)
{
  (void)n;
  return p[1];
}

int caller(void)
{
  int a[3] = {1, -2, 3};
  return second(a, 3);  // <- here
}
''', "0065 item 10: the caller's element 1 is negative, so the quantified requires over `a + 1` (elements 1 and 2) fails at the call",
    'one precondition at the call', rows=[['precondition']], twin='tests/memory/ptr_spec_forall_offset_args.c')

add('ptr_spec_forall_two_args_wrong.c', 'error', H + NONDEC + '''
int wrong(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 2 <= n && cerastes_forall(nondec, p, p + 1, n - 1))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == 1)
{
  (void)n;
  return p[1] <= p[0] ? 1 : 0;  // <- here
}
''', "0065 item 10 (S52 (e)): the array is sorted (nondecreasing) so `p[1] <= p[0]` is not implied (equal elements make it true, a rise makes it false): the claim `r == 1` fails",
    'one postcondition at the return', rows=[['postcondition']], twin='tests/memory/ptr_spec_forall_two_args_one_root.c')

add('ptr_spec_forall_two_args_caller_wrong.c', 'error', H + NONDEC + '''
int f01(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 2 <= n && cerastes_forall(nondec, p, p + 1, n - 1))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == 1)
{
  (void)n;
  return p[0] <= p[1] ? 1 : 0;
}

int use_unsorted(void)
{
  int a[3] = {1, 3, 2};
  return f01(a, 3);  // <- here
}
''', "0065 item 10 (S52 (e)): `{1, 3, 2}` is not sorted: element 1 (3) is above element 2 (2), the second class's slot 0 shifted by one; the call's precondition fails ONLY when the tie reads the second argument's offset (dropped, the second class compares a[i] with a[i] and a false call verifies: the spike's mutant)",
    'one precondition at the call', rows=[['precondition']], twin='tests/memory/ptr_spec_forall_two_args_one_root.c')

add('ptr_spec_forall_offset_check_wrong.c', 'error', H + NONNEG + '''
int use(void)
{
  int a[4] = {1, -2, 3, 4};
  CERASTES_CHECK(cerastes_forall(nonneg, &a[1], 3));  // <- here
  return a[0];
}
''', "0065 item 10: element 1 of the local array is negative and the quantified check starts at `&a[1]`",
    'one check at the check', rows=[['check']], twin='tests/memory/ptr_spec_forall_offset_check.c')

add('ptr_spec_apply_offset_check_wrong.c', 'error', H + SUMTO + '''
int use(void)
{
  int a[3] = {1, 2, 3};
  CERASTES_CHECK(sum_to(a + 1, 1) == 1);  // <- here
  return a[0];
}
''', "0065 item 10 (off-by-one twin): `sum_to(a + 1, 1)` is a[1] = 2, not a[0] = 1: the application's interval is at the offset",
    'one check at the check', rows=[['check']], twin='tests/memory/ptr_spec_apply_offset_check.c')

# ------------------------------------------------------------------ rejected pins
def R(name, body, pins, pre, rows, twin, unsure='', mode='c23, c++20', ext='c'):
    pre = 'rejected at each marked line (' + pre + ')'
    add(name, 'rejected', body, pins, pre, twin=twin, rows=rows, unsure=unsure, mode=mode, ext=ext)

ANN = 'cerastes-unsupported_annotation'
EXP = 'cerastes-unsupported_expression'
R('ptr_spec_reject_range_pair_offsets.c', H + '''
int pair1(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p + 1, n))  // <- here
{
  (void)p;
  return n;
}

int pair2(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))  // <- here
{
  (void)p;
  return n;
}

int pair3(int *p, int k, int n)
    CERASTES_REQUIRES(0 <= k && cerastes_owns_range(p + k, n))
    CERASTES_ENSURES(cerastes_owns_range(p + n, n))  // <- here
{
  (void)p;
  (void)k;
  return n;
}
''', "0065 item 8 (the plan's trap 5 of Part C: UNSOUND IF MISSED): a pair whose offsets differ is refused, never matched: Silicon is no backstop (a contract with its ensures at the requires' offset verifies): `p` against `p + 1`, `p + 1` against `p`, `p + k` against `p + n`; the ensures atom is rejected with \"another count or offset\"",
    "edg-backend report 5 probes r08, r10, r12b (gate open); rows at each ensures atom", [ANN] * 3, 'tests/memory/ptr_spec_range_offset_get_set.c')

R('ptr_spec_reject_range_below.c', H + '''
int f1(int *p, int k, int n)
    CERASTES_REQUIRES(0 <= k && cerastes_owns_range(p - k, n))  // <- here
{
  (void)p;
  return n;
}

int f2(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p - 1, n))  // <- here
{
  (void)p;
  return n;
}

int f3(int *p, int k)
    CERASTES_REQUIRES(0 <= k && cerastes_owns(*(p - k)))  // <- here
{
  (void)p;
  return k;
}
''', "0065 items 1, 8 and 9: a range or an element BELOW the pointer (`owns_range(p - k, n)`, `reads_range(p - 1, n)`, `owns(*(p - k))`) is rejected at its C line (M8); write the pointer and the offset as `p` and `p + k`",
    "edg-backend report 5 probes r04, e04 (gate open)", [ANN] * 3, 'tests/memory/ptr_spec_range_offset_var.c')

R('ptr_spec_reject_range_k_plus_p.c', H + '''
int f(int *p, int k, int n)
    CERASTES_REQUIRES(0 <= k && cerastes_owns_range(k + p, n))  // <- here
{
  (void)p;
  return n;
}
''', "0065 item 8 (OPEN, edg-backend report 5 Q1): `owns_range(k + p, n)`, the integer first: the record names `p + k` and `&p[k]`, so the encoder refuses it with \"write the pointer first\"",
    "edg-backend report 5 probe r05; the default build is a refusal", [ANN], 'tests/memory/ptr_spec_range_offset_var.c',
    unsure='DEPENDS ON Q1: if the orchestrator says `k + p` is accepted, delete this file and add `k + p` to ptr_spec_range_offset_var.c')

R('ptr_spec_reject_range_row.c', H + '''
int f1(int (*m)[3], int n)
    CERASTES_REQUIRES(n > 2 && cerastes_owns_range(m + 1, n))  // <- here
{
  (void)m;
  return n;
}

int f2(int (*m)[3], int n)
    CERASTES_REQUIRES(n > 2 && cerastes_owns_range(&m[1], n))  // <- here
{
  (void)m;
  return n;
}
''', "0065 item 1 and question 492: a pointer to an array (a row pointer) is refused before any offset form is read: `m + 1` and `&m[1]` of a row parameter",
    "edg-backend report 5 probes r06, r06b (gate open)", [EXP] * 2, 'tests/memory/ptr_spec_range_offset_get_set.c')

R('ptr_spec_reject_range_offset_forms.c', H + '''
CERASTES_PURE int one(void)
{
  return 1;
}

int f_result(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n))
    CERASTES_ENSURES(r, cerastes_owns_range(p + r, n))  // <- here
{
  (void)p;
  return 0;
}

int f_memory(int *p, int *q, int n)
    CERASTES_REQUIRES(n > 2 && cerastes_owns(*q) && cerastes_owns_range(p + *q, n))  // <- here
{
  (void)p;
  return 0;
}

int f_call(int *p, int n)
    CERASTES_REQUIRES(n > 2 && cerastes_owns_range(p + one(), n))  // <- here
{
  (void)p;
  return 0;
}

int f_cast(int *p, int n)
    CERASTES_REQUIRES(n > 2 && cerastes_owns_range((int *)(p + 1), n))  // <- here
{
  (void)p;
  return 0;
}

int f_const(const int *p, int n)
    CERASTES_REQUIRES(n > 2 && cerastes_owns_range(p + 1, n))  // <- here
{
  (void)p;
  return 0;
}
''', "0065 item 8 (questions 494, 495): the offset `k` is held to the count's rule: no result, no memory read, no call; a cast pointer is not the parameter's own elements; `owns_range` of a `const` pointee takes `reads_range`",
    "edg-backend report 5 probes r07, r19, r20, r23, r15 (gate open)", [ANN, EXP, ANN, ANN, ANN], 'tests/memory/ptr_spec_range_offset_get_set.c')

R('ptr_spec_reject_range_global_base.c', H + '''
int g[8];

int f_range(int n)
    CERASTES_REQUIRES(n > 2 && cerastes_owns_range(g + 1, n))  // <- here
{
  return n;
}

int f_elem(int n)
    CERASTES_REQUIRES(n > 2 && cerastes_owns(g[1]))  // <- here
{
  return n;
}
''', "0065 items 1, 7 and 9 (question 491): the base of a range or an element atom in a contract is a pointer parameter: a global array's `g + 1` and `g[1]` are rejected at their C line (M8)",
    "edg-backend report 5 probes r13, e16 (gate open)", [EXP, EXP], 'tests/memory/ptr_spec_range_offset_get_set.c')

R('ptr_spec_reject_range_pure_own_contract.c', H + '''
CERASTES_PURE int range_pure(const int *p, int n)
    CERASTES_REQUIRES(n > 2 && cerastes_reads_range(p + 1, n))  // <- here
{
  return p[1];
}

CERASTES_PURE int elem_pure(const int *p, int n)
    CERASTES_REQUIRES(n > 2 && cerastes_reads(p[1]))  // <- here
{
  return p[1];
}
''', "0065 items 1, 7 and 8 (question 493; edg-backend report 5 Q2): a `pure` function's own requires and ensures stay closed to range and element atoms at an offset (M4.5f1)",
    "edg-backend report 5 probes r22, e24 (gate open)", [ANN, ANN], 'tests/memory/ptr_spec_range_offset_get_set.c',
    unsure='DEPENDS ON Q2 (confirmed by the record: item 1; a different answer from the orchestrator removes this file)')

R('ptr_spec_reject_elem_atom_live.c', H + '''
int f1(int *p, int n)
    CERASTES_REQUIRES(n > 2 && cerastes_live(p[1]))  // <- here
{
  (void)p;
  return 0;
}

int f2(int *p, int n)
    CERASTES_REQUIRES(n > 2 && cerastes_live(p + 1))  // <- here
{
  (void)p;
  return 0;
}

int f3(int *p, int n)
    CERASTES_REQUIRES(n > 2 && cerastes_live(&p[1]))  // <- here
{
  (void)p;
  return 0;
}
''', "0065 items 1 and 9: `live` of an element or of an offset pointer is rejected (M8): `live(p)` already says the object is live",
    "edg-backend report 5 probes e05, e06, e07 (gate open)", [ANN] * 3, 'tests/memory/ptr_spec_elem_atom_get_set.c')

R('ptr_spec_reject_elem_atom_forms.c', H + '''
struct S {
  int x;
  int y;
};

int f_member(struct S *p, int n)
    CERASTES_REQUIRES(n > 2 && cerastes_owns(p[1].x))  // <- here
{
  (void)p;
  return 0;
}

int f_beside_cell(int *p, int n)
    CERASTES_REQUIRES(n > 2 && cerastes_owns(*p) && cerastes_owns(p[1]))  // <- here
{
  (void)p;
  return 0;
}

int f_two_elements(int *p, int n)
    CERASTES_REQUIRES(n > 2 && cerastes_owns(p[1]) && cerastes_owns(p[2]))  // <- here
{
  (void)p;
  return 0;
}

int f_pair_differs(int *p, int n)
    CERASTES_REQUIRES(n > 2 && cerastes_owns(p[1]))
    CERASTES_ENSURES(cerastes_owns(p[2]))  // <- here
{
  (void)p;
  return 0;
}

int f_beside_range(int *p, int n)
    CERASTES_REQUIRES(n > 2 && cerastes_owns_range(p, n) && cerastes_owns(p[1]))  // <- here
{
  (void)p;
  return 0;
}

int f_result_index(int *p, int n)
    CERASTES_REQUIRES(n > 2 && cerastes_owns(p[1]))
    CERASTES_ENSURES(r, cerastes_owns(p[r]))  // <- here
{
  (void)p;
  return 1;
}

int f_const(const int *p, int n)
    CERASTES_REQUIRES(n > 2 && cerastes_owns(p[1]))  // <- here
{
  (void)p;
  return 0;
}
''', "0065 items 1, 8 and 9: what an element atom may not be: an atom on one MEMBER of an element (`owns(p[1].x)`: the whole element is owned, M8), beside `owns(*p)` or `owns_range(p, n)` (one atom per parameter, M4.8), two elements, an ensures on another element than the requires' (partner differs), an index that is the result, an `owns` of a `const` pointee",
    "edg-backend report 5 probes e08, e09, e10, e11, e20, e19, e13 (gate open)", [ANN] * 7, 'tests/memory/ptr_spec_elem_atom_get_set.c')

R('ptr_spec_reject_elem_atom_zero_vs_range.c', H + '''
int f(int *p, int n)
    CERASTES_REQUIRES(n > 0 && cerastes_owns(p[0]))
    CERASTES_ENSURES(cerastes_owns_range(p, 1))  // <- here
{
  (void)p;
  return 0;
}
''', "0065 items 8 and 9 (OPEN, edg-backend report 5 Q5): `owns(p[0])` as the requires atom and `owns_range(p, 1)` as the ensures atom: the element atom's count is a `long` constant 1, a written `1` is an `int` and `same_pure_expr` compares by type, so the encoder refuses the pair as \"another count or offset\"",
    "edg-backend report 5 section 6 Q5; the default build is a refusal", [ANN], 'tests/memory/ptr_spec_elem_atom_get_set.c',
    unsure='DEPENDS ON Q5: if the orchestrator says the pair must match, change this file to a `verified` positive (keep the body) and move it to tests/memory/')

R('ptr_spec_reject_range_negative_offset.c', H + '''
int f(int *p, int n)
    CERASTES_REQUIRES(n > 3 && cerastes_owns_range(&p[-1], n))  // <- here
{
  (void)p;
  return 0;
}
''', "0065 item 8 (OPEN, edg-backend report 5 Q7): a CONSTANT negative offset (`&p[-1]`) is below the pointer like `p - k`; the encoder builds it and the lowering's `0 <= k` shape line would be the only check, today the final \"no lowering yet\" refusal stops it",
    "edg-backend report 5 probes k01, k02; the draft row is the refusal at the C line", [ANN], 'tests/memory/ptr_spec_range_offset_var.c',
    unsure='DEPENDS ON Q7: if the encoder refuses a constant k < 0 at its C line the row is as written (the tag may be unsupported_annotation or unsupported_expression: the first run decides under question 160); if the lowering owns it, the row is a verification error at the call-free clause and this file changes')

R('ptr_spec_reject_forall_base_forms.c', H + NONNEG + '''
int g[8];

int f_sub(const int *p, int n)
    CERASTES_REQUIRES(n > 3 && cerastes_reads_range(p, n) && cerastes_forall(nonneg, p - 1, n - 1))  // <- here
{
  (void)p;
  return 0;
}

int f_cond(const int *p, int n)
    CERASTES_REQUIRES(n > 3 && cerastes_reads_range(p, n) && cerastes_forall(nonneg, n > 5 ? p + 1 : p, n - 1))  // <- here
{
  (void)p;
  return 0;
}

int f_global(const int *p, int n)
    CERASTES_REQUIRES(n > 3 && cerastes_reads_range(p, n) && cerastes_forall(nonneg, g + 1, 3))  // <- here
{
  (void)p;
  return 0;
}

const int *f_result(const int *p, int n)
    CERASTES_REQUIRES(n > 3 && cerastes_reads_range(p, n))
    CERASTES_ENSURES(r, cerastes_forall(nonneg, r + 1, 1))  // <- here
{
  return p;
}

int f_memory(const int *p, int *q, int n)
    CERASTES_REQUIRES(n > 3 && cerastes_reads_range(p, n) && cerastes_owns(*q) && cerastes_forall(nonneg, p + *q, 1))  // <- here
{
  (void)p;
  return 0;
}

int f_cell(void)
{
  int x = 1;
  CERASTES_CHECK(cerastes_forall(nonneg, &x, 1));  // <- here
  return x;
}
''', "0065 items 7 and 10 (question 491; edg-backend report 5 Q3): the pointer argument of a quantifier may be `&a[c]`, `&p[c]`, `a + c`, `p + c` over a base the position accepts: NOT `p - c` (Q3), not a conditional or other nested arithmetic, not a global array or the result as the base in a contract, not an offset that reads memory, not `&x` of a cell",
    "edg-backend report 5 probes a03, a10, a11, a12, a13, a09 (gate open); each row at its clause line", [EXP, EXP, EXP, EXP, EXP, ANN], 'tests/memory/ptr_spec_forall_offset_args.c',
    unsure="`f_sub` (the `p - c` argument) DEPENDS ON Q3: if the orchestrator says `p - c` is accepted for quantifiers and applications, delete `f_sub` and move its form to the positives")

R('ptr_spec_reject_apply_base_forms.c', H + SUMTO + '''
int f_sub(const int *p, int n)
    CERASTES_REQUIRES(n > 3 && cerastes_reads_range(p, n) && sum_to(p - 1, n - 1) == 0)  // <- here
{
  (void)p;
  return 0;
}

const int *f_result(const int *p, int n)
    CERASTES_REQUIRES(n > 3 && cerastes_reads_range(p, n))
    CERASTES_ENSURES(r, sum_to(r + 1, 1) == 0)  // <- here
{
  return p;
}

int f_cell(void)
{
  int x = 1;
  CERASTES_CHECK(sum_to(&x, 1) == 1);  // <- here
  return x;
}

int f_cond(int c)
{
  int a[4] = {1, 2, 3, 4};
  CERASTES_CHECK(sum_to(c ? &a[1] : a, 2) == 0);  // <- here
  return a[0];
}
''', "0065 item 10: the same refusals for a `pure` application that reads through its pointer argument: `p - c` (Q3), the result, `&x` of a cell, a conditional argument",
    "edg-backend report 5 probes a24, a32, a26, n03 (gate open)", [EXP, EXP, ANN, ANN], 'tests/memory/ptr_spec_apply_offset_check.c',
    unsure='`f_sub` DEPENDS ON Q3 as in ptr_spec_reject_forall_base_forms.c')

R('ptr_spec_reject_forall_check_nested.c', H + NONNEG + '''
int f_cond(int *p, int n, int c)
    CERASTES_REQUIRES(n > 3 && cerastes_owns_range(p, n))
{
  int *q = p;
  CERASTES_CHECK(cerastes_forall(nonneg, c ? q + 1 : q, 2));  // <- here
  return q[0];
}

int f_nested(int c)
{
  int a[4] = {1, 2, 3, 4};
  CERASTES_CHECK(cerastes_forall(nonneg, (a + 1) + 1, 2));  // <- here
  return a[0] + c;
}

int f_cond_addr(int c)
{
  int a[4] = {1, 2, 3, 4};
  CERASTES_CHECK(cerastes_forall(nonneg, c ? &a[1] : a, 2));  // <- here
  return a[0];
}
''', "0065 item 10 (advisor point 5, edg-backend report 5 section 3): the argument's top node may be built, nothing nested in it: a conditional with pointer arithmetic below the top, `(a + 1) + 1`, a conditional of element addresses",
    "edg-backend report 5 probes n01, n04, n02 (gate open)", [EXP, EXP, ANN], 'tests/memory/ptr_spec_forall_offset_check.c')

R('ptr_spec_reject_forall_global_const_offset.c', H + NONNEG + SUMTO + '''
int g[8];

int f_forall(int n)
    CERASTES_REQUIRES(n > 3)
{
  CERASTES_CHECK(cerastes_forall(nonneg, g + 1, 3));  // <- here
  return 0;
}

int f_apply(int n)
    CERASTES_REQUIRES(n > 3)
{
  CERASTES_CHECK(sum_to(g + 1, 3) == sum_to(g + 1, 3));  // <- here
  return 0;
}
''', "0065 item 10 (OPEN, edg-backend report 5 Q4): a global array plus a CONSTANT (`g + 1`) in a check is an address constant the front end folds; `annotation_position()` refuses folded constants, so only a variable offset (`g + n`) is accepted (probes a27b, a35: built)",
    "edg-backend report 5 probe a27 (gate open)", [EXP, EXP], 'tests/memory/ptr_spec_forall_offset_check.c',
    unsure='DEPENDS ON Q4: if the orchestrator says the constant form is accepted, the two functions become positives (a global array with a constant offset in a check)')

R('ptr_spec_reject_forall_addr_deref.cpp', H + NONNEG + '''
int f(const int *p, int n)
    CERASTES_REQUIRES(n > 3 && cerastes_reads_range(p, n) && cerastes_forall(nonneg, &*(p + 1), n - 1))  // <- here
{
  (void)p;
  return 0;
}
''', "0065 item 2 and edg-backend report 5 Q6: C++'s `&*(p + 1)` as the pointer argument is refused as `&x` (the address of anything but a local or a member); C23 folds it to `p + 1` and builds it (so this pin is C++ only, a `.cpp` file)",
    "edg-backend report 5 probe a33, c++20 column (gate open)", [ANN], 'tests/memory/ptr_spec_forall_offset_args.c',
    mode='c++20', ext='cpp', unsure='DEPENDS ON Q6 (a mode difference accepted by record 0065 item 2)')

# ---------------------------------------------------------------- write
readme = ['# tests-c-draft: DRAFTS of the tests of record 0065 items 8, 9 and 10 (Part C, next session). None is run.',
          '', 'Written by test-mutator instance 2 at 2026-12-03 from record 0065 items 8 to 10 (their "Amended before Part C\'s code" and "S52" paragraphs) and edg-backend report 5 (sections 3 and 6). A draft is a normal test file (headers, rows by `// <- here`), checked only by `build/m4.5e2/check_here.py` (rows equal the marker lines) and `scripts/run_tests.py --check-headers` and, for positives, compiled natively by `build/m4.5e2/native.sh`: NOTHING went through Silicon or `cerastes verify`.',
          'Every `Pre-registered` line says the row was written BEFORE any run; the first run on the joined Part C build decides under question 160 (a count, line or neighbouring category the first run shows is corrected at once, with the advisor if it is not just that).',
          'Rows: `V` = `expect: verified` + native-ok; `E cat` = `expect: error cat @ L<marker line>`; `R tag` = `expect: rejected tag @ L<marker line>` (the tag is the one the gate-open build printed in edg-backend\'s probes: `cerastes-unsupported_annotation` = ANN, `cerastes-unsupported_expression` = EXP).',
          '', '| file | row(s) | twin | open question / UNSURE |', '|---|---|---|---|']
os.makedirs(root + '/memory/negative', exist_ok=True)
for s in files:
    d = 'memory' if s['kind'] == 'verified' else 'memory/negative'
    p = f"{root}/{d}/{s['name']}"
    hdr = []
    body_lines = s['body'].split('\n')
    # compute marker lines after the header (header length depends on kind)
    nrows = 0
    if s['kind'] == 'verified':
        hdr = ['// expect: verified', '// expect: native-ok']
    else:
        nrows = sum(len(r) if isinstance(r, list) else 1 for r in s['rows'])
    n_hdr_fixed = 3 + (1 if s['twin'] else 0) + 2     # mode (1) + [twin] + Pins + Pre-registered ... computed below
    mode = f"// mode: {s['mode']}"
    tail = [mode]
    if s['twin']:
        tail.append('// twin: ' + s['twin'])
    tail.append('// Pins: ' + s['pins'])
    tail.append('// Pre-registered from record 0065 items 8 to 10 (Part C, session 2 draft), before any run: ' + s['pre'] + ((' UNSURE: ' + s['unsure']) if s['unsure'] else ''))
    # marker lines
    marks_idx = [i for i, l in enumerate(body_lines) if '<- here' in l]
    if s['kind'] in ('error', 'rejected'):
        assert len(marks_idx) == len(s['rows']), (s['name'], len(marks_idx), len(s['rows']))
        exp_lines = None
        h = len(tail) + nrows
        rows = []
        for i, r in zip(marks_idx, s['rows']):
            line = h + i + 1
            cats = r if isinstance(r, list) else [r]
            for c in cats:
                rows.append(f"// expect: {s['kind']} {c} @ L{line}")
        hdr = rows
    else:
        assert not marks_idx, s['name']
    text = '\n'.join(hdr + tail) + '\n' + s['body'] + '\n'
    open(p, 'w').write(text)
    if s['kind'] == 'verified':
        rr = 'V'
    else:
        rr = ', '.join(sorted({h2.split()[3] + ' @ ' + h2.split('@ ')[1] for h2 in hdr}, key=lambda x: int(x.split('@ L')[1]))).replace('cerastes-unsupported_annotation', 'ANN').replace('cerastes-unsupported_expression', 'EXP')
        rr = ('R ' if s['kind'] == 'rejected' else 'E ') + rr
    readme.append(f"| `{d}/{s['name']}` | {rr} | {s['twin'] or '-'} | {s['unsure'] or ''} |")
open(root + '/README.md', 'w').write('\n'.join(readme) + '\n')
print(len(files), 'files')
