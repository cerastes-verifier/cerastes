// expect: rejected cerastes-unsupported_annotation @ L14
// mode: c++20
// twin: tests/memory/ptr_spec_forall_offset_args.c
// Pins: 0065 item 2 and edg-backend report 5 Q6: C++'s `&*(p + 1)` as the pointer argument is refused as `&x` (the address of anything but a local or a member); C23 folds it to `p + 1` and builds it (so this pin is C++ only, a `.cpp` file)
// Pre-registered from record 0065 items 8 to 10 (Part C, session 2 draft), before any run: rejected at each marked line (edg-backend report 5 probe a33, c++20 column (gate open)) UNSURE: DEPENDS ON Q6 (a mode difference accepted by record 0065 item 2)
#include <cerastes.h>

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
