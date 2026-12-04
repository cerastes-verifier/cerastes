// expect: error out-of-bounds @ L15
// mode: c23, c++20
// twin: tests/memory/ptr_spec_struct_values.c
// Pins: 0065 item 7 over structures: the obligation of `&p[i]` in an ensures (the twin of `addr` in ptr_spec_struct_values.c, with `i <= n` dropped; WAITS ON THE ORCHESTRATOR with that file: audit round C-a finding 6, question 530: if the value form over structures is refused, this file is a pin of that refusal at the same line): the requires gives 0 <= i but not i <= n, so the address may pass the one-past-the-end address of the range of structures; the row of f__wf fails at the ensures clause. A bodiless declaration, so the body's own rows do not add a second error
// Pre-registered from record 0065 item 7, before any run: out-of-bounds at the ensures clause. UNSURE: the category and the line, as in ptr_spec_result_add_bound_wrong.c
#include <cerastes.h>

struct P {
  int x;
  int y;
};

struct P *addr_unbounded(struct P *p, int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= i)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == &p[i]);  // <- here

void use(void)
{
  struct P a[3] = {{1, 2}, {3, 4}, {5, 6}};
  struct P *e = addr_unbounded(a, 3, 1);
  (void)e;
}
