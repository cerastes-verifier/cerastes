// expect: rejected cerastes-unsupported_annotation @ L28
// expect: rejected cerastes-unsupported_annotation @ L30
// expect: rejected cerastes-unsupported_annotation @ L35
// expect: rejected cerastes-unsupported_annotation @ L38
// mode: c23, c++20
// twin: tests/memory/const_arr_struct.c
// Pins: `cerastes_old` of an element, an array under a quantifier, and the contracts of a function with no body and of `main` that read an element
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>


struct P {
  int x;
  int y;
};

static const struct P T[2] = {{1, 2}, {3, 4}};

static const bool F[3] = {true, true, true};

CERASTES_PURE bool set(int i, const bool *a, int n)
{
  return !(0 <= i && i < n) || a[i];
}

int f(void)
    CERASTES_ENSURES(r, r == cerastes_old(T[1].x))  // <- here
{
  CERASTES_CHECK(cerastes_forall(set, F, 3));  // <- here
  return T[1].x;
}

int peek(int i)
    CERASTES_REQUIRES(0 <= i && i < 2 && T[i].x > 0);  // <- here

int main(void)
    CERASTES_ENSURES(r, r >= 0 && T[1].y > 0)  // <- here
{
  int v = peek(1);
  return v - v + T[0].x - 1 + (F[1] - F[1]);
}
