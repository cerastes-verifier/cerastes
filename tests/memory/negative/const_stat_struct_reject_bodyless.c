// expect: rejected cerastes-unsupported_annotation @ L17
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_contract.c
// Pins: M8: the contract of a function with no body reads a member (a trusted contract would read cells it holds nothing of)
// Tag and line first read from a front-end run of the same form (the refusals are not predictions)
#include <cerastes.h>
#include <stddef.h>

struct point {
  int x;
  int y;
};

static const struct point P = {3, 4};

int ext(void)
    CERASTES_ENSURES(r, r == P.x);  // <- here

int main(void)
{
  int v = ext();
  return v - v;
}
