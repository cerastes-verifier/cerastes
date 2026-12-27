// expect: rejected cerastes-unsupported_expression @ L21
// expect: rejected cerastes-unsupported_expression @ L26
// expect: rejected cerastes-unsupported_expression @ L30
// mode: c23, c++20
// twin: tests/memory/const_arr_struct.c
// Pins: a `pure` function, a predicate and a lemma that read an element of a `const` array of structures
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

const struct P T[2] = {{1, 2}, {3, 4}};

CERASTES_PURE int at(int i)
    CERASTES_REQUIRES(0 <= i && i < 2)
{
  return T[i].x;  // <- here
}

CERASTES_PREDICATE bool one_at(int i)
{
  return T[i].y == 2;  // <- here
}

CERASTES_LEMMA(void t_lemma(int i)
    CERASTES_REQUIRES(0 <= i && i < 2 && T[i].x > 0)  // <- here
    CERASTES_ENSURES(true)
{
})

int main(void)
{
  return 0;
}
