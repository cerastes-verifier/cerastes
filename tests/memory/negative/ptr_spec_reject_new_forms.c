// expect: rejected cerastes-unsupported_expression @ L23
// expect: rejected cerastes-unsupported_expression @ L30
// expect: rejected cerastes-unsupported_expression @ L39
// expect: rejected cerastes-unsupported_expression @ L46
// expect: rejected cerastes-unsupported_expression @ L53
// expect: rejected cerastes-unsupported_expression @ L60
// expect: rejected cerastes-unsupported_expression @ L72
// expect: rejected cerastes-unsupported_annotation @ L80
// mode: c23, c++20
// twin: tests/memory/ptr_spec_result_add.c
// Pins: 0065 items 1 and 7 (session 3; no draft of session 2 and no probe of edg-backend report 5 held these): the value form `p ± i` or `&p[e]` in a contract over a base that is not a pointer parameter is rejected at its C line (M8, question 491): a global array (`g + 1`), an array member (`&s->a[1]`), the result (`r + 1`), a row-pointer parameter (`m + 1`, question 492), and a read at an offset over a global (`*(g + 1)`, question 502; `g[1]` is accepted); a loop measure and a function's `decreases` with `p - q` or `p + i` are Part D5's (the encoder's text names Part D); and item 1's own example of two atoms on one parameter, a range split in two (owns_range(p, k) && owns_range(p + k, n - k): M4.8, record 0060 item 1)
// Rows corrected by R2 (test-mutator-2, Task 3 item 1: one run of this file, a copy, on the frozen build of aeffe16c, both modes): every row below is what the frozen binaries print today (L23, L30, L39, L46, L53 and the two measures L60 and L72 are unsupported_expression; L80 is unsupported_annotation). Two lines of the draft printed an extra error today and were rewritten without changing a row: `(void)m;` of a row pointer (a refusal of its own: a row pointer used as a value) became `(void)n;`, and the pointer orderings `p <= q` of measure_fn's requires and of measure_loop's invariant (item 7's forms, accepted once Part C lands) were dropped, so the file holds one refusal per marked line. UNSURE after Part C: the tag of the measures L60 and L72 (the record says only that the encoder's text names Part D, not the tag; the frozen text is the old pointer-arithmetic refusal's, tag unsupported_expression; a re-tag to unsupported_annotation would be a change the record does not state: ask), the texts of all rows (they re-point), and whether the refusal of two atoms (L80) still comes with the old text's tag; the rest of the rows are expected to keep their tags
#include <cerastes.h>

struct S {
  int a[4];
  int n;
};

int g[8];

int val_global(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && g + 1 != p)  // <- here
{
  (void)p;
  return n;
}

int val_member(struct S *s, int *p)
    CERASTES_REQUIRES(cerastes_owns(*s) && cerastes_live(p) && &s->a[1] != p)  // <- here
{
  (void)s;
  (void)p;
  return 0;
}

int *val_result(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 1)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r + 1 != p)  // <- here
{
  (void)n;
  return p;
}

int val_row(int (*m)[3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(m, n) && n > 1 && m + 1 != m)  // <- here
{
  (void)n;
  return n;
}

int val_read_global(int n)
    CERASTES_REQUIRES(cerastes_reads(g) && n > 1 && *(g + 1) == 0)  // <- here
{
  return n;
}

int measure_fn(int *p, int *q)
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q))
    CERASTES_DECREASES(q - p)  // <- here
{
  (void)p;
  (void)q;
  return 0;
}

int measure_loop(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n)
{
  int *q = p;
  CERASTES_INVARIANT(0 <= n)
  CERASTES_DECREASES(n - (q - p))  // <- here
  while (q < p + n) {
    q++;
  }
  return 0;
}

int range_split(int *p, int k, int n)
    CERASTES_REQUIRES(0 <= k && k <= n && cerastes_owns_range(p, k) && cerastes_owns_range(p + k, n - k))  // <- here
{
  (void)p;
  return 0;
}
