// expect: error permission @ L56
// expect: error permission @ L62
// expect: error precondition @ L68
// expect: error permission @ L75
// expect: error uninitialized @ L81
// expect: error uninitialized @ L88
// expect: error permission @ L95
// expect: error postcondition @ L103
// expect: error postcondition @ L111
// expect: error permission @ L117
// expect: error postcondition @ L125
// expect: error check @ L135
// expect: error postcondition @ L145
// mode: c23, c++20
// twin: tests/memory/array_rows_param_depth3_calls.c
// Pins: a count past the cube (permission, with owns and with reads), a count of zero under n > 0 (precondition), a symbolic count that may pass the cube (permission), a cube or part of it uninitialized (uninitialized), a forwarder that holds a read range and passes it to an owner (permission), a value lost or asserted wrongly through a call or through a declaration without a body (postcondition), a false check after three calls (check: no vacuity) and a postcondition on a cell the function does not write. The probe function that made the count one too many by n + 1 (three rows, one an overflow) is not taken Rows, one per function: bad_cube_too_many: permission at L56; bad_cube_too_many_reads: permission at L62; bad_cube_zero: precondition at L68; bad_cube_sym_count: permission at L75; bad_cube_uninit: uninitialized at L81; bad_cube_part_uninit: uninitialized at L88; bad_forward_reads_to_owns: permission at L95; bad_forward_value_lost: postcondition at L103; bad_ext_value: postcondition at L111; bad_ext_past: permission at L117; bad_extw_lost: postcondition at L125; bad_vacuity_after_calls: check at L135; bad_return_more: postcondition at L145.
// Pre-registered from record 0064 items 8 and 13 (Three dimensions: calls, counts and forwarding of a range over matrices) and from audit round A3's measured output of c2/c2c_calls.c (the category at the marked line, both modes, snapshot c260a8b0), before any run on the joined build j3: one error per function, at its marked line.
#include <cerastes.h>

int wm(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && a[0][1][2] == 7 && r == 0)
{
  (void)n;
  a[0][1][2] = 7;
  return 0;
}

int rm(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && r == a[0][1][2])
{
  (void)n;
  return a[0][1][2];
}

int third(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n >= 3)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && r == a[2][1][2])
{
  (void)n;
  return a[2][1][2];
}

int ext(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && r == a[0][0][0]);

int extw(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && a[0][0][0] == 3);

int bad_cube_too_many(void)
{
  int c[2][2][3] = {};
  return wm(c, 3);  // <- here
}

int bad_cube_too_many_reads(void)
{
  int c[2][2][3] = {};
  return third(c, 3);  // <- here
}

int bad_cube_zero(void)
{
  int c[2][2][3] = {};
  return wm(c, 0);  // <- here
}

int bad_cube_sym_count(int n)
    CERASTES_REQUIRES(1 <= n && n <= 3)
{
  int c[2][2][3] = {};
  return rm(c, n);  // <- here
}

int bad_cube_uninit(void)
{
  int c[2][2][3];
  return rm(c, 2);  // <- here
}

int bad_cube_part_uninit(void)
{
  int c[2][2][3];
  c[0][1][2] = 1;
  return rm(c, 1);  // <- here
}

int bad_forward_reads_to_owns(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n))
{
  return wm(a, n);  // <- here
}

int bad_forward_value_lost(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1 && a[1][0][0] == 4)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && r == 4)
{
  wm(a, n);
  return a[1][0][0];  // <- here
}

int bad_ext_value(void)
    CERASTES_ENSURES(r, r == 5)
{
  int c[2][2][3] = {};
  c[0][0][0] = 4;
  return ext(c, 2);  // <- here
}

int bad_ext_past(void)
{
  int c[2][2][3] = {};
  return ext(c, 3);  // <- here
}

int bad_extw_lost(void)
    CERASTES_ENSURES(r, r == 0)
{
  int c[2][2][3] = {};
  extw(c, 2);
  return c[1][1][1];  // <- here
}

int bad_vacuity_after_calls(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n))
{
  wm(a, n);
  ext(a, n);
  extw(a, n);
  CERASTES_CHECK(1 == 2);  // <- here
  return 0;
}

int bad_return_more(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n) && a[0][0][0] == 1)
{
  (void)n;
  a[0][0][1] = 1;
  return 0;  // <- here
}
