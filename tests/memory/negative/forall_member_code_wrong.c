// expect: error check @ L38
// expect: error out-of-bounds @ L45
// expect: error uninitialized @ L56
// expect: error invariant-entry @ L64
// expect: error invariant-preserved @ L76
// (predicted beside it: `error permission @ L89`; corrected once: over a named array the framing row of the loop stands behind the bound row, so past the end only the bound is reported)
// expect: error out-of-bounds @ L89
// mode: c23, c++20
// twin: tests/memory/forall_member_code.c
// Pins: 0082 item 6 (F2), 0061 items 9 and 10 twin, one fault per function: `wrong_fact` holds a zero element, `past` names one element more than the member has, `unwritten` leaves val[2] unwritten under a claim that holds whatever it is, `not_at_entry` claims zeros before the loop writes them, `not_kept` writes i under a zero invariant, `past_in_loop` names one element more than the member has in an invariant (the framing row and the bound row)
// Pre-registered from record 0082 item 6 (F2), before the code
#include <cerastes.h>
#include <stddef.h>

struct table {
  int len;
  int val[4];
};

CERASTES_PURE bool pos_at(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] > 0;
}

CERASTES_PURE bool any_at(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] - a[i] == 0;
}

CERASTES_PURE bool zero_at(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] == 0;
}

int wrong_fact(void)
{
  struct table s = {4, {1, 2, 0, 4}};
  CERASTES_CHECK(cerastes_forall(pos_at, s.val, 4)); // <- chk
  return s.len;
}

int past(void)
{
  struct table s = {4, {1, 2, 3, 4}};
  CERASTES_CHECK(cerastes_forall(any_at, s.val, 5)); // <- pastchk
  return s.len;
}

int unwritten(void)
{
  struct table s;
  s.len = 4;
  s.val[0] = 1;
  s.val[1] = 1;
  s.val[3] = 1;
  CERASTES_CHECK(cerastes_forall(any_at, s.val, 4)); // <- unw
  return s.len;
}

int not_at_entry(void)
{
  struct table s = {4, {1, 2, 3, 4}};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && cerastes_forall(zero_at, s.val, 4)) // <- entry
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    i = i + 1;
  }
  return s.len;
}

int not_kept(void)
{
  struct table s;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && cerastes_forall(zero_at, s.val, i)) // <- kept
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    s.val[i] = i;
    i = i + 1;
  }
  return s.val[0];
}

int past_in_loop(void)
{
  struct table s = {4, {1, 2, 3, 4}};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_forall(any_at, s.val, 5)) // <- pastloop
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
  return s.len;
}
