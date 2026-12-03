// expect: error permission @ L24
// mode: c23, c++20
// twin: tests/memory/range_struct_pass_matrix_member.c
// Pins: 0065 item 11 (question 343, Part X): a `?:` argument one arm of which is &p[n], one past the range, passed to a callee that has no atom on its parameter: one permission at the call; the message names no expression ("passes a pointer", the argument is not a plain operand, audit round X item 8)
// Pre-registered from record 0065 item 11 (Part X), before any run: one permission at the call, "passes a pointer, which may point outside the structures this function holds". UNSURE: whether the row fails for the &p[n] arm only (c is unknown, so the path with c true fails once and the path with c false verifies: one error)
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

void sink(struct P *)
{
  (void)0;
}

void pass_cond(struct P *p, int n, int c)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  (void)n;
  sink(c ? &p[n] : NULL);  // <- here
}
