// expect: error invariant-preserved @ L20
// expect: error invariant-preserved @ L35
// expect: error invariant-entry @ L51
// expect: error invariant-entry @ L66
// expect: error invariant-entry @ L81
// expect: error permission @ L95
// expect: error termination @ L110
// mode: c23, c++20
// twin: tests/memory/array_rows_param_depth3_inv.c
// Pins: an invariant that claims the cell the loop writes (invariant-preserved, by name and at a symbolic index), an invariant that claims another cell equal to the first, differing in the first, the second or the third index (invariant-entry), an invariant read with no atom (permission) and a measure that reads another cell (termination) Rows, one per function: bad_inv_written: invariant-preserved at L20; bad_inv_written_sym: invariant-preserved at L35; bad_inv_entry_other_first: invariant-entry at L51; bad_inv_entry_other_second: invariant-entry at L66; bad_inv_entry_other_third: invariant-entry at L81; bad_inv_no_atom: permission at L95; bad_measure_other: termination at L110.
// Pre-registered from record 0064 item 10 (loops: reads of a cell in an invariant and a measure) and item 13 (Three dimensions) and from audit round A3's measured output of l1/l1b_inv.c (the category at the marked line, both modes, snapshot c260a8b0), before any run on the joined build j3: one error per function, at its marked line.
#include <cerastes.h>

int bad_inv_written(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1 && a[1][1][2] == 5)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n))
{
  (void)n;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && a[1][1][2] == 5)  // <- here
  CERASTES_DECREASES(3 - i)
  while (i < 3)
  {
    a[1][1][2] = i;
    i = i + 1;
  }
  return 0;
}

int bad_inv_written_sym(int a[][2][3], int n, int x, int y, int z)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1 && a[1][1][2] == 5 && 0 <= x && x < n && 0 <= y && y < 2 && 0 <= z && z < 3)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && a[1][1][2] == 5)  // <- here
  CERASTES_DECREASES(3 - i)
  while (i < 3)
  {
    a[x][y][z] = 5 + i;
    i = i + 1;
  }
  return 0;
}

int bad_inv_entry_other_first(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n > 1 && a[0][1][2] == 5)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n))
{
  (void)n;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && a[1][1][2] == 5)  // <- here
  CERASTES_DECREASES(3 - i)
  while (i < 3)
  {
    i = i + 1;
  }
  return 0;
}

int bad_inv_entry_other_second(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n > 1 && a[1][0][2] == 5)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n))
{
  (void)n;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && a[1][1][2] == 5)  // <- here
  CERASTES_DECREASES(3 - i)
  while (i < 3)
  {
    i = i + 1;
  }
  return 0;
}

int bad_inv_entry_other_third(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n > 1 && a[1][1][1] == 5)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n))
{
  (void)n;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && a[1][1][2] == 5)  // <- here
  CERASTES_DECREASES(3 - i)
  while (i < 3)
  {
    i = i + 1;
  }
  return 0;
}

int bad_inv_no_atom(int a[][2][3], int n)
    CERASTES_REQUIRES(n > 1)
{
  (void)n;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && a[1][1][2] == 5)  // <- here
  CERASTES_DECREASES(3 - i)
  while (i < 3)
  {
    i = i + 1;
  }
  return 0;
}

int bad_measure_other(int a[][2][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1 && a[1][1][2] >= 0 && a[1][1][1] >= 0)
    CERASTES_ENSURES(r, cerastes_owns_range(a, n))
{
  (void)n;
  CERASTES_INVARIANT(a[1][1][2] >= 0 && a[1][1][1] >= 0)
  CERASTES_DECREASES(a[1][1][1])  // <- here
  while (a[1][1][2] > 0)
  {
    a[1][1][2] = a[1][1][2] - 1;
  }
  return 0;
}
