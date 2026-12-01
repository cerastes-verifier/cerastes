// expect: error permission @ L21
// expect: error permission @ L29
// expect: error permission @ L37
// expect: error permission @ L45
// expect: error permission @ L53
// expect: error permission @ L61
// expect: error permission @ L69
// expect: error permission @ L77
// expect: error permission @ L86
// expect: error permission @ L93
// expect: error permission @ L101
// expect: error permission @ L109
// expect: error permission @ L117
// mode: c23, c++20
// twin: tests/memory/array_rows_param_depth3_frame.c
// Pins: a contract read outside what the atom frames is permission at the clause: one function per index (too high, negative), a symbolic first or third index that may reach outside, a read in an ensures the atom does not return, a read before its atom, a read with no atom, and a cell of the other parameter's shape Rows, one per function: bad_frame_first: permission at L21; bad_frame_second: permission at L29; bad_frame_third: permission at L37; bad_frame_first_neg: permission at L45; bad_frame_second_neg: permission at L53; bad_frame_third_neg: permission at L61; bad_frame_sym: permission at L69; bad_frame_sym_third: permission at L77; bad_frame_ensures: permission at L86; bad_frame_before_atom: permission at L93; bad_frame_no_atom: permission at L101; bad_frame_ensures_not_returned: permission at L109; bad_frame_other_shape: permission at L117.
// Pre-registered from record 0064 item 7 (contract reads are framed by the atoms of the clause) and item 13 (Three dimensions) and from audit round A3's measured output of w1/w1c_frame.c (the category at the marked line, both modes, snapshot c260a8b0), before any run on the joined build j3: one error per function, at its marked line.
#include <cerastes.h>

int bad_frame_first(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n > 0 && a[n][0][0] == 0)  // <- here
    CERASTES_ENSURES(r, cerastes_reads_range(a, n))
{
  (void)n;
  return 0;
}

int bad_frame_second(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n > 0 && a[0][2][0] == 0)  // <- here
    CERASTES_ENSURES(r, cerastes_reads_range(a, n))
{
  (void)n;
  return 0;
}

int bad_frame_third(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n > 0 && a[0][0][3] == 0)  // <- here
    CERASTES_ENSURES(r, cerastes_reads_range(a, n))
{
  (void)n;
  return 0;
}

int bad_frame_first_neg(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 0 && a[-1][0][0] == 0)  // <- here
    CERASTES_ENSURES(r, cerastes_owns_range(a, n))
{
  (void)n;
  return 0;
}

int bad_frame_second_neg(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1 && a[1][-1][0] == 0)  // <- here
    CERASTES_ENSURES(r, cerastes_owns_range(a, n))
{
  (void)n;
  return 0;
}

int bad_frame_third_neg(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1 && a[0][1][-1] == 0)  // <- here
    CERASTES_ENSURES(r, cerastes_owns_range(a, n))
{
  (void)n;
  return 0;
}

int bad_frame_sym(int a[][2][3], int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 0 && 0 <= i && i <= n && a[i][0][0] == 0)  // <- here
    CERASTES_ENSURES(r, cerastes_owns_range(a, n))
{
  (void)n;
  return 0;
}

int bad_frame_sym_third(int a[][2][3], int n, int l)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 0 && 0 <= l && l <= 3 && a[0][0][l] == 0)  // <- here
    CERASTES_ENSURES(r, cerastes_owns_range(a, n))
{
  (void)n;
  return 0;
}

int bad_frame_ensures(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && a[0][2][0] == 0)  // <- here
{
  (void)n;
  return 0;
}

int bad_frame_before_atom(int a[][2][3], int n)
    CERASTES_REQUIRES(n > 0 && a[0][0][0] == 0 && cerastes_owns_range(a, n))  // <- here
    CERASTES_ENSURES(r, cerastes_owns_range(a, n))
{
  (void)n;
  return 0;
}

int bad_frame_no_atom(int a[][2][3], int n)
    CERASTES_REQUIRES(n > 0 && a[0][0][0] == 0)  // <- here
{
  (void)n;
  return 0;
}

int bad_frame_ensures_not_returned(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 0)
    CERASTES_ENSURES(r, a[0][0][0] == 0)  // <- here
{
  (void)n;
  a[0][0][0] = 0;
  return 0;
}

int bad_frame_other_shape(int a[][2][3], int n, int b[][3][2], int m)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && cerastes_owns_range(b, m) && n > 0 && m > 0 && a[0][0][2] == 0 && a[0][2][0] == 0)  // <- here
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && cerastes_owns_range(b, m))
{
  (void)n;
  (void)m;
  return 0;
}
