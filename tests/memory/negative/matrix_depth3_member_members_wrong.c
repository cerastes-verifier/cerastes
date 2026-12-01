// expect: error postcondition @ L33
// expect: error postcondition @ L44
// expect: error postcondition @ L54
// mode: c23, c++20
// twin: tests/memory/matrix_depth3_member_members.c
// Pins: record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]): each result is off by one from the verified sum (six for five, seven for eight, four for three), so each function fails its own postcondition at the return
// Pre-registered from record 0064 item 13 (Three dimensions, shape (ii): v[i].m[j][l]), before any run: each marked line is the one error of its function
#include <cerastes.h>

struct WF {
  int m[2][2];
  int n;
};

struct WM {
  int a;
  int m[2][2];
  int b;
};

struct WA {
  int a[3];
  int m[2][2];
};

int first(int i, int j, int l)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 2 && 0 <= l && l < 2)
    CERASTES_ENSURES(r, r == 6)
{
  struct WF v[2];
  v[i].m[j][l] = 5;
  v[i].n = 1;
  return v[i].m[j][l];  // <- here
}

int middle(int i, int j, int l)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 2 && 0 <= l && l < 2)
    CERASTES_ENSURES(r, r == 7)
{
  struct WM v[2];
  v[i].a = 1;
  v[i].m[j][l] = 5;
  v[i].b = 2;
  return v[i].a + v[i].m[j][l] + v[i].b;  // <- here
}

int beside_array(int i, int j, int k, int l)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 3 && 0 <= k && k < 2 && 0 <= l && l < 2)
    CERASTES_ENSURES(r, r == 4)
{
  struct WA v[2];
  v[i].a[j] = 1;
  v[i].m[k][l] = 2;
  return v[i].a[j] + v[i].m[k][l];  // <- here
}
