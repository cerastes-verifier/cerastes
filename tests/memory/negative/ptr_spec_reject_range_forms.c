// expect: rejected cerastes-unsupported_annotation @ L21
// expect: rejected cerastes-unsupported_annotation @ L28
// expect: rejected cerastes-unsupported_annotation @ L35
// expect: rejected cerastes-unsupported_annotation @ L42
// expect: rejected cerastes-unsupported_expression @ L49
// expect: rejected cerastes-unsupported_expression @ L56
// expect: rejected cerastes-unsupported_expression @ L65
// expect: rejected cerastes-unsupported_expression @ L71
// expect: rejected cerastes-unsupported_annotation @ L83
// expect: rejected cerastes-unsupported_expression @ L90
// expect: rejected cerastes-unsupported_annotation @ L97
// expect: rejected cerastes-unsupported_annotation @ L104
// record 0078 item 3 (S15, question 1522): L111 (an owning atom over a pointer to `const`) is accepted now
// mode: c23, c++20
// twin: tests/memory/ptr_spec_range_offset_var.c
// Pins: 0065 items 1, 8 and 9 (merged from session 2's range_below, k_plus_p, row, global_base and offset_forms pins; every row probe-confirmed by edg-backend report 5 on the gate-open build): a range or element BELOW the pointer (p - k, reads_range(p - 1, n), owns(*(p - k))) and the integer first (owns_range(k + p, n), session 3, settled with the advisor: stays rejected, M8); a row-pointer parameter at an offset (m + 1, &m[1], question 492); a global array base (g + 1, g[1], question 491); and the offset's own rules (question 495: no result, no memory read, no call, a cast pointer is not the parameter's own elements, owns_range of a const pointee takes reads_range). One rejected form per function
// Pre-registered from record 0065 (Part C), before any run: rejected at each marked line; the drafts merged here and what each was pre-registered as: ptr_spec_reject_range_below.c: from record 0065 items 8 to 10 (Part C, session 2 draft), before any run: rejected at each marked line (edg-backend report 5 probes r04, e04 (gate open)) || ptr_spec_reject_range_k_plus_p.c: from record 0065 items 8 to 10 (Part C, session 2 draft), before any run: rejected at each marked line (edg-backend report 5 probe r05; the default build is a refusal) UNSURE: DEPENDS ON Q1: if the orchestrator says `k + p` is accepted, delete this file and add `k + p` to ptr_spec_range_offset_var.c || ptr_spec_reject_range_row.c: from record 0065 items 8 to 10 (Part C, session 2 draft), before any run: rejected at each marked line (edg-backend report 5 probes r06, r06b (gate open)) || ptr_spec_reject_range_global_base.c: from record 0065 items 8 to 10 (Part C, session 2 draft), before any run: rejected at each marked line (edg-backend report 5 probes r13, e16 (gate open)) || ptr_spec_reject_range_offset_forms.c: from record 0065 items 8 to 10 (Part C, session 2 draft), before any run: rejected at each marked line (edg-backend report 5 probes r07, r19, r20, r23, r15 (gate open))
#include <cerastes.h>

int below_range(int *p, int k, int n)
    CERASTES_REQUIRES(0 <= k && cerastes_owns_range(p - k, n))  // <- here
{
  (void)p;
  return n;
}

int below_reads(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p - 1, n))  // <- here
{
  (void)p;
  return n;
}

int below_elem(int *p, int k)
    CERASTES_REQUIRES(0 <= k && cerastes_owns(*(p - k)))  // <- here
{
  (void)p;
  return k;
}

int k_plus_p(int *p, int k, int n)
    CERASTES_REQUIRES(0 <= k && cerastes_owns_range(k + p, n))  // <- here
{
  (void)p;
  return n;
}

int row_add(int (*m)[3], int n)
    CERASTES_REQUIRES(n > 2 && cerastes_owns_range(m + 1, n))  // <- here
{
  // m stays unused: `(void)m;` is a use of the row pointer as a value, which is refused at its own line
  return n;
}

int row_addr(int (*m)[3], int n)
    CERASTES_REQUIRES(n > 2 && cerastes_owns_range(&m[1], n))  // <- here
{
  // m stays unused: `(void)m;` is a use of the row pointer as a value, which is refused at its own line
  return n;
}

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
    CERASTES_REQUIRES(n > 2 && cerastes_owns_range(p + 1, n))
{
  (void)p;
  return 0;
}
