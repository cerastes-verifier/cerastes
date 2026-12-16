// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0063 items 3, 7 and 9 over the three character types (item 1): a global array of each type declared with an initializer, its values known in main, sizeof, a function that owns it and writes one element (the neighbour kept by cerastes_old), a function that reads it at a variable index under 0 <= i < 3
// Pre-registered from record 0075 item 1 (Part A), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
static char gc[3] = {1, 2, 3};
static signed char gs[3] = {-1, -2, -3};
static unsigned char gu[3] = {250, 251, 252};


int get_c(int i)
    CERASTES_REQUIRES(cerastes_reads(gc) && 0 <= i && i < 3)
    CERASTES_ENSURES(r, cerastes_reads(gc))
{
  return gc[i];
}

void set_c(void)
    CERASTES_REQUIRES(cerastes_owns(gc))
    CERASTES_ENSURES(cerastes_owns(gc) && gc[1] == 9 && gc[0] == cerastes_old(gc[0]))
{
  gc[1] = 9;
}


int get_s(int i)
    CERASTES_REQUIRES(cerastes_reads(gs) && 0 <= i && i < 3)
    CERASTES_ENSURES(r, cerastes_reads(gs))
{
  return gs[i];
}

void set_s(void)
    CERASTES_REQUIRES(cerastes_owns(gs))
    CERASTES_ENSURES(cerastes_owns(gs) && gs[1] == -9 && gs[0] == cerastes_old(gs[0]))
{
  gs[1] = -9;
}


int get_u(int i)
    CERASTES_REQUIRES(cerastes_reads(gu) && 0 <= i && i < 3)
    CERASTES_ENSURES(r, cerastes_reads(gu))
{
  return gu[i];
}

void set_u(void)
    CERASTES_REQUIRES(cerastes_owns(gu))
    CERASTES_ENSURES(cerastes_owns(gu) && gu[1] == 255 && gu[0] == cerastes_old(gu[0]))
{
  gu[1] = 255;
}

int main(void)
{
  CERASTES_CHECK(gc[0] == 1 && gc[2] == 3 && gs[1] == -2 && gu[0] == 250 && gu[2] == 252);
  CERASTES_CHECK(sizeof(gc) == 3 && sizeof(gs) / sizeof(gs[0]) == 3 && sizeof(gu) == 3);
  set_c();
  set_s();
  set_u();
  CERASTES_CHECK(gc[1] == 9 && gc[0] == 1);
  CERASTES_CHECK(gs[1] == -9 && gs[0] == -1);
  CERASTES_CHECK(gu[1] == 255 && gu[0] == 250);
  int i = 2;
  int a = get_c(i);
  int b = get_s(i);
  int c = get_u(i);
  return a - a + b - b + c - c;
}
