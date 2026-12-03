// expect: error permission @ L26
// expect: error permission @ L26
// mode: c23, c++20
// twin: tests/memory/range_struct_past_end.c
// Pins: 0065 item 11 (question 343, Part X; questions 497, 498): &p[n] passed to a callee whose only atom on that parameter is live(q): the call line carries TWO permission reports, the new row's (passes `&p[n]`, which may point outside the structures this function holds) and the callee's own live row's ("calls `watch`, which needs `&p[n]` to point to a live object"); the harness compares category and line, so both rows are registered; the frozen build before Part X reports one error at the call, the callee's live row, and none at the closing brace
// Pre-registered after the first run, under question 160 and the advisor's word (question 498): both rows, as the run printed them in both modes; the pre-run registration (one permission at the call) was wrong on the second row
#include <cerastes.h>

struct P {
  int x;
  int y;
};

void watch(struct P *q)
    CERASTES_REQUIRES(cerastes_live(q))
    CERASTES_ENSURES(cerastes_live(q))
{
  (void)q;
}

void pass_live(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  (void)n;
  watch(&p[n]);  // <- here
}
