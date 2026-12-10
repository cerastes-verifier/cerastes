// expect: rejected cerastes-sequence @ L20
// expect: rejected cerastes-sequence @ L26
// expect: rejected cerastes-sequence @ L32
// expect: rejected cerastes-sequence @ L38
// expect: rejected cerastes-sequence @ L44
// expect: rejected cerastes-sequence @ L50
// expect: rejected cerastes-sequence @ L56
// expect: rejected cerastes-sequence @ L62
// expect: frontend-warning nonobject_pointer_arithmetic @ L20
// mode: c23, c++20
// twin: tests/annotations/seq_empty.c
// Pins: 0074 item 2 ("every other operator, conversion or use of a sequence is refused"): `+`, `[]`, `*`, `<`, `!`, `&&`, a sequence as the test of `?:`, a call, a conversion to an integer
// Pre-registered from record 0074 (Part A), before any run: nine rejections `sequence`, one per function, at the return line (EDG may refuse `s + 1` and `s[0]` on a function pointer before the back end: those two become `frontend-error`, question 160) Corrected before its first run (question 160, edg-backend report 5): `s[0]` is EDG's own #852 (`expr_not_object_pointer`) and ended the run before the back end; it is now seq_reject_index.c, and the lines that remain are the reader's `sequence`; and the `s + 1` line also prints EDG's #1143-D (`nonobject_pointer_arithmetic`, arithmetic on a pointer to a function type) in both modes, listed as a `frontend-warning` (a `rejected` test lists the warnings it prints)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool op_add(cerastes_seq(int) s, int k)
    CERASTES_REQUIRES(0 <= k)
{
  return s + 1 != s;  // <- here
}

CERASTES_PURE bool op_deref(cerastes_seq(int) s, int k)
    CERASTES_REQUIRES(0 <= k)
{
  return *s == s;  // <- here
}

CERASTES_PURE bool op_less(cerastes_seq(int) s, cerastes_seq(int) t, int k)
    CERASTES_REQUIRES(0 <= k)
{
  return s < t;  // <- here
}

CERASTES_PURE bool op_not(cerastes_seq(int) s, int k)
    CERASTES_REQUIRES(0 <= k)
{
  return !s;  // <- here
}

CERASTES_PURE bool op_and(cerastes_seq(int) s, cerastes_seq(int) t, int k)
    CERASTES_REQUIRES(0 <= k)
{
  return s && t;  // <- here
}

CERASTES_PURE int op_test(cerastes_seq(int) s, int k)
    CERASTES_REQUIRES(0 <= k)
{
  return s ? 1 : 2;  // <- here
}

CERASTES_PURE int op_call(cerastes_seq(int) s, int k)
    CERASTES_REQUIRES(0 <= k)
{
  return s(0);  // <- here
}

CERASTES_PURE long op_convert(cerastes_seq(int) s, int k)
    CERASTES_REQUIRES(0 <= k)
{
  return (long)s;  // <- here
}
