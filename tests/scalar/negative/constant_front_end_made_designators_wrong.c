// expect: error postcondition @ L16
// c-only: a designated initializer of C
// twin: tests/scalar/constant_front_end_made_designators.c
// Pins: record 0020, question 1614: the twin: the member that a designated initializer does not write is zero
#include <cerastes.h>

struct Pair { int first; int second; };

static const int file_scope[4] = {0, 0, 5};
static const int file_scope_empty[2] = {};

int of_a_structure(void)
    CERASTES_ENSURES(r, r == 4)
{
  struct Pair p = {.second = 3};
  return p.first * 10 + p.second;
}

int of_an_array(void)
    CERASTES_ENSURES(r, r == 5)
{
  int a[4] = {0, 0, 5};
  return a[0] + a[2] + a[3];
}

int of_file_scope_arrays(void)
    CERASTES_ENSURES(r, r == 5)
{
  return file_scope[1] + file_scope[2] + file_scope_empty[1];
}

int of_empty_braces(void)
    CERASTES_ENSURES(r, r == 0)
{
  int x = {};
  int* p = {};
  struct Pair q = {};
  x = x + q.second;
  return x + (p == nullptr ? 0 : 1);
}

int of_a_static_local(void)
    CERASTES_ENSURES(r, r == 0)
{
  static const int table[3] = {0};
  return table[0] + table[2];
}

int main(void)
    CERASTES_ENSURES(r, r == 0)
{
  int x = {};
  x = x + 1;
}
