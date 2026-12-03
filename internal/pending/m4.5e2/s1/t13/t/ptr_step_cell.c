// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 6: the six update forms on a pointer that lives in a cell: through a pointer to it ((*pp)++ and the rest, StoreE on the cell) and on an address-taken local by name (q++ with &q taken)
// Pre-registered from record 0065 item 6, before any run: verifies
#include <cerastes.h>

int pp_inc_post(void)
    CERASTES_ENSURES(r, r == 2)
{
  int a[3] = {1, 2, 3};
  int *q = a;
  int **pp = &q;
  (*pp)++;
  return *q;
}

int pp_inc_pre(void)
    CERASTES_ENSURES(r, r == 2)
{
  int a[3] = {1, 2, 3};
  int *q = a;
  int **pp = &q;
  ++(*pp);
  return *q;
}

int pp_dec_post(void)
    CERASTES_ENSURES(r, r == 2)
{
  int a[3] = {1, 2, 3};
  int *q = a + 2;
  int **pp = &q;
  (*pp)--;
  return *q;
}

int pp_dec_pre(void)
    CERASTES_ENSURES(r, r == 2)
{
  int a[3] = {1, 2, 3};
  int *q = a + 2;
  int **pp = &q;
  --(*pp);
  return *q;
}

int pp_add(void)
    CERASTES_ENSURES(r, r == 3)
{
  int a[3] = {1, 2, 3};
  int *q = a;
  int **pp = &q;
  (*pp) += 2;
  return *q;
}

int pp_sub(void)
    CERASTES_ENSURES(r, r == 1)
{
  int a[3] = {1, 2, 3};
  int *q = a + 2;
  int **pp = &q;
  (*pp) -= 2;
  return *q;
}

int taken_inc_post(void)
    CERASTES_ENSURES(r, r == 2)
{
  int a[3] = {1, 2, 3};
  int *q = a;
  [[maybe_unused]] int **pp = &q;
  q++;
  return *q;
}

int taken_inc_pre(void)
    CERASTES_ENSURES(r, r == 2)
{
  int a[3] = {1, 2, 3};
  int *q = a;
  [[maybe_unused]] int **pp = &q;
  ++q;
  return *q;
}

int taken_dec_post(void)
    CERASTES_ENSURES(r, r == 2)
{
  int a[3] = {1, 2, 3};
  int *q = a + 2;
  [[maybe_unused]] int **pp = &q;
  q--;
  return *q;
}

int taken_dec_pre(void)
    CERASTES_ENSURES(r, r == 2)
{
  int a[3] = {1, 2, 3};
  int *q = a + 2;
  [[maybe_unused]] int **pp = &q;
  --q;
  return *q;
}

int taken_add(void)
    CERASTES_ENSURES(r, r == 3)
{
  int a[3] = {1, 2, 3};
  int *q = a;
  [[maybe_unused]] int **pp = &q;
  q += 2;
  return *q;
}

int taken_sub(void)
    CERASTES_ENSURES(r, r == 1)
{
  int a[3] = {1, 2, 3};
  int *q = a + 2;
  [[maybe_unused]] int **pp = &q;
  q -= 2;
  return *q;
}
