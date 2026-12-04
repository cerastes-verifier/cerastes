// expect: rejected cerastes-unsupported_annotation @ L9
// expect: rejected cerastes-unsupported_annotation @ L15
// mode: c23, c++20
// twin: tests/memory/range_owning_param.c
// Pins: 0065 item 8 (the paragraph "`owning(n)` on a parameter beside a range atom at an offset", audit round C-b's probes r46 and r47): `CERASTES_OWNING_N(n)` is `p == NULL || owns_range(p, n)`, so a range atom at an offset on the same parameter (`owns_range(p + 1, n)`) or an element atom (`owns(p[1])`) is a second range on one parameter: refused by the encoder at the parameter's line (`unsupported_annotation`, the text names `owning` beside a range atom that is in one list only; M4.8 takes two atoms on one parameter)
// Pre-registered from the auditor's probes r46 and r47 of round C-b (their output in the lane's build/audit-C-b/out: unsupported_annotation at the parameter's line, rc=2, both modes), before any run in this file: two rejected rows
#include <cerastes.h>

void range_at_offset(int n, int *p CERASTES_OWNING_N(n))  // <- here
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && 1 <= n)
{
  (void)p;
}

void element_at_offset(int n, int *p CERASTES_OWNING_N(n))  // <- here
    CERASTES_REQUIRES(cerastes_owns(p[1]) && 2 <= n)
{
  (void)p;
}
