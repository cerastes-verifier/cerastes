// expect: error postcondition @ L25
// expect: error postcondition @ L31
// expect: error postcondition @ L37
// mode: c23, c++20
// twin: tests/memory/const_arr_enum.c
// Pins: a wrong value of a listed, the last and a zero-filled element of an enumeration array, read through a range lend and by name
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

enum color { RED, GREEN, BLUE };

static const enum color C[4] = {BLUE, GREEN, BLUE};

static int code(const enum color *p, int i)
    CERASTES_REQUIRES(cerastes_reads_range(p, 4) && 0 <= i && i < 4)
    CERASTES_ENSURES(r, cerastes_reads_range(p, 4) && r == (p[i] == BLUE ? 1 : 0))
{
  return p[i] == BLUE ? 1 : 0;
}

int middle(void)
    CERASTES_ENSURES(r, r == 1)
{
  return code(C, 1);  // <- here
}

int last(void)
    CERASTES_ENSURES(r, r == 0)
{
  return C[2] == BLUE;  // <- here
}

int zero(void)
    CERASTES_ENSURES(r, r == 1)
{
  return C[3] == BLUE;  // <- here
}

int main(void)
{
  return 0;
}
