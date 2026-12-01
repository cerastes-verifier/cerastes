// expect: error null-dereference @ L20
// expect: error permission @ L20
// expect: error null-dereference @ L27
// expect: error permission @ L27
// expect: error check @ L36
// mode: c23, c++20
// twin: tests/memory/matrix_depth3_member_pointer_cell.c
// Pins: record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]) and question 392: a pointer parameter with no atom is not the cell of the array of structures beside it and owns nothing: a write and a read through it are null-dereference and permission (two errors at the line), and a claim that the pick left the cell at zero fails at its check
// Pre-registered from record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]) and question 392; the categories and lines were measured on the audit probes bad_unatomed_write, bad_unatomed_read and bad_check_pick, before any run: each marked line is the error of its function (a line with two categories has both)
#include <cerastes.h>

struct WF {
  int m[2][3];
  int n;
};

int unatomed_write(int *q)
{
  struct WF v[2] = {};
  *q = 1;  // <- here
  return v[0].m[0][0];
}

int unatomed_read(int *q)
{
  struct WF v[2] = {};
  return *q + v[0].m[0][0];  // <- here
}

int check_pick(int c)
{
  struct WF v[2] = {};
  int x = 0;
  int *q = c ? &v[0].m[0][0] : &x;
  *q = 5;
  CERASTES_CHECK(v[0].m[0][0] == 0);  // <- here
  return 0;
}
