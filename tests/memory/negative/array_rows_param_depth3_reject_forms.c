// expect: rejected cerastes-unsupported_annotation @ L15
// expect: rejected cerastes-unsupported_annotation @ L16
// expect: rejected cerastes-unsupported_annotation @ L22
// expect: rejected cerastes-unsupported_annotation @ L30
// expect: rejected cerastes-unsupported_annotation @ L38
// expect: rejected cerastes-unsupported_type @ L67
// expect: rejected cerastes-unsupported_type @ L75
// mode: c23, c++20
// twin: tests/memory/array_rows_param_depth3.c
// Pins: 0064 item 13 (Three dimensions, "A range atom under a guard over these shapes is rejected" (question 397), "Carried over as written": the markers of item 2, the address of a row or of a matrix): on a row parameter int a[][2][3], an owns_range under a guard in the requires and in the ensures, must_init, ref_to_uninit and owning(n) on it, the address of a matrix (&a[1]) and the address of a row (&a[0][1]) of its range passed to a range callee stay rejected; one function per form
// Pre-registered from audit round A3's probes n1/m09, m01, m02, m03, m06 and m07 (each alone, both modes, snapshot c260a8b0; the row parameter's position is open in A3's tree as in j5, so the tags are measured, none is from the record alone), before any run on the joined build: the guarded atom is two rows (the requires and the ensures), the markers unsupported_annotation at the parameter's line, the two addresses unsupported_type at the call; combined in one file here, which was not measured
#include <cerastes.h>

int guarded(int a[][2][3], int n)
    CERASTES_REQUIRES(n > 1 && (n == 5 || cerastes_owns_range(a, n)))  // <- here
    CERASTES_ENSURES(r, n == 5 || cerastes_owns_range(a, n))  // <- here
{
  (void)n;
  return 0;
}

void marker_must_init(CERASTES_MUST_INIT int a[][2][3], int n)  // <- here
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 0)
    CERASTES_ENSURES(cerastes_owns_range(a, n))
{
  (void)n;
  a[0][0][0] = 1;
}

void marker_ref_to_uninit(CERASTES_REF_TO_UNINIT int a[][2][3], int n)  // <- here
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 0)
    CERASTES_ENSURES(cerastes_owns_range(a, n))
{
  (void)n;
  a[0][0][0] = 1;
}

void marker_owning(int n, int a CERASTES_OWNING_N(n) [][2][3])  // <- here
{
  (void)n;
  (void)a[0][0][0];
}

int wm(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && a[0][1][2] == 7 && r == 0)
{
  (void)n;
  a[0][1][2] = 7;
  return 0;
}

int wr(int b[][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(b, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(b, n))
{
  (void)n;
  b[0][2] = 8;
  return 0;
}

int address_of_matrix(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n))
{
  (void)n;
  return wm(&a[1], 1);  // <- here
}

int address_of_row(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n))
{
  (void)n;
  return wr(&a[0][1], 1);  // <- here
}
