// audit C-b item 8: markers on a parameter whose range atom is at an offset
#include <cerastes.h>
void fill3(int *p CERASTES_MUST_INIT)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, 3))
    CERASTES_ENSURES(cerastes_owns_range(p + 1, 3))
{ p[1] = 1; p[2] = 2; p[3] = 3; }
void w_fill_short_first(int *p CERASTES_MUST_INIT)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, 3))
    CERASTES_ENSURES(cerastes_owns_range(p + 1, 3))
{ p[2] = 2; p[3] = 3;
} /* W L11: p[1] left */
void w_fill_short_last(int *p CERASTES_MUST_INIT)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, 3))
    CERASTES_ENSURES(cerastes_owns_range(p + 1, 3))
{ p[1] = 1; p[2] = 2;
} /* W L16: p[3] left */
int w_callee_reads_first(int *p CERASTES_MUST_INIT)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, 3))
    CERASTES_ENSURES(r, cerastes_owns_range(p + 1, 3))
{ int x = p[1]; /* W L20: not promised initialised */
  p[1] = 1; p[2] = 2; p[3] = 3; return x; }
int w_callee_reads_last(int *p CERASTES_MUST_INIT)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, 3))
    CERASTES_ENSURES(r, cerastes_owns_range(p + 1, 3))
{ int x = p[3]; /* W L25 */
  p[1] = 1; p[2] = 2; p[3] = 3; return x; }
int ok_use(void) { CERASTES_UNINIT int a[5]; fill3(a); return a[1] + a[2] + a[3]; }
int w_use_below(void) { CERASTES_UNINIT int a[5]; fill3(a);
  return a[0]; /* W L29 uninitialized */
}
int w_use_above(void) { CERASTES_UNINIT int a[5]; fill3(a);
  return a[4]; /* W L32 uninitialized */
}
int ok_use_derived(void) { CERASTES_UNINIT int a[5]; fill3(a + 1); return a[2] + a[3] + a[4]; }
int w_use_derived_below(void) { CERASTES_UNINIT int a[5]; fill3(a + 1);
  return a[1]; /* W L36 */
}
void wr2(int *p CERASTES_REF_TO_UNINIT)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, 3))
    CERASTES_ENSURES(cerastes_owns_range(p + 1, 3));
int ok_ref_kept(void) { int a[5] = {1, 2, 3, 4, 5}; wr2(a); return a[0] + a[4] + a[1] + a[2] + a[3]; }
int w_ref_unwritten(void) { CERASTES_UNINIT int a[5]; a[0] = 1; a[4] = 1; wr2(a);
  return a[2]; /* W L43: wr2 promises nothing */
}
int ok_ref_outside(void) { CERASTES_UNINIT int a[5]; a[0] = 1; a[4] = 1; wr2(a); return a[0] + a[4]; }
int w_ref_callee_reads(int *p CERASTES_REF_TO_UNINIT)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, 3))
    CERASTES_ENSURES(r, cerastes_owns_range(p + 1, 3))
{ return p[2]; /* W L49 */
}
void fillk(int *p CERASTES_MUST_INIT, int k, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + k, n) && 0 <= k && k <= 100 && 0 <= n && n <= 100)
    CERASTES_ENSURES(cerastes_owns_range(p + k, n));
int ok_usek(void) { CERASTES_UNINIT int a[5]; fillk(a, 2, 2); return a[2] + a[3]; }
int w_usek_below(void) { CERASTES_UNINIT int a[5]; fillk(a, 2, 2);
  return a[1]; /* W L56 */
}
int w_usek_above(void) { CERASTES_UNINIT int a[5]; fillk(a, 2, 2);
  return a[4]; /* W L59 */
}
// a plain (unmarked) callee at an offset needs initialised elements over exactly its interval
int rd3(const int *p) CERASTES_REQUIRES(cerastes_reads_range(p + 1, 3)) CERASTES_ENSURES(r, cerastes_reads_range(p + 1, 3));
int ok_plain(void) { CERASTES_UNINIT int a[5]; a[1] = 1; a[2] = 2; a[3] = 3; return rd3(a); }
int w_plain_first(void) { CERASTES_UNINIT int a[5]; a[0] = 1; a[2] = 2; a[3] = 3;
  return rd3(a); /* W L65 uninitialized: a[1] */
}
int w_plain_last(void) { CERASTES_UNINIT int a[5]; a[1] = 1; a[2] = 2; a[4] = 3;
  return rd3(a); /* W L68 uninitialized: a[3] */
}
