// expect: rejected cerastes-unsupported_annotation @ L16
// expect: rejected cerastes-array_address_null_test @ L26
// mode: c++20
// twin: tests/memory/ptr_spec_forall_offset_args.c
// Pins: 0065 item 2 and edg-backend report 5 Q6: C++'s `&*(p + 1)` as the pointer argument is refused as `&x` (the address of anything but a local or a member); C23 folds it to `p + 1` and builds it (so this pin is C++ only, a `.cpp` file)
// Added by test-mutator-2 (Task 3 item 4, question 510 settled): `null_test`, `check(g + 1 != NULL)`: an integer constant folded from addresses stays refused (record 0065 item 1, question 478), and in C++ it is the front end's own row, tag array_address_null_test as in global_array_reject_expressions.c (the C23 spelling is ptr_spec_reject_global_null_c.c); UNSURE: that C++ reports THIS tag for `g + 1` (the orchestrator's word: "C++ has its own array_address_null_test row"; no run has seen it). Pre-registered from record 0065 items 8 to 10 (Part C, session 2 draft), before any run: rejected at each marked line (edg-backend report 5 probe a33, c++20 column (gate open)) UNSURE: DEPENDS ON Q6 (a mode difference accepted by record 0065 item 2)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

int f(const int *p, int n)
    CERASTES_REQUIRES(n > 3 && cerastes_reads_range(p, n) && cerastes_forall(nonneg, &*(p + 1), n - 1))  // <- here
{
  (void)p;
  return 0;
}

int g[8];

int null_test(void)
{
  CERASTES_CHECK(g + 1 != NULL);  // <- here
  return 0;
}
