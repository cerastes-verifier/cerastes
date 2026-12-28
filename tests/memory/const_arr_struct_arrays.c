// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 7: a `const` array of structures with an `int` array member and a `char` array member: elements of the members read, `T[i].w` lent as a range
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct row {
  int w[2];
  char tag[3];
};

static const struct row T[2] = {{{10, 20}, {97, 98}}, {{30}, {99}}};

static int second(const int *p)
    CERASTES_REQUIRES(cerastes_reads_range(p, 2))
    CERASTES_ENSURES(r, cerastes_reads_range(p, 2) && r == p[1])
{
  return p[1];
}

int weight(int i, int j)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 2)
    CERASTES_ENSURES(r, r == T[i].w[j])
{
  return T[i].w[j];
}

int main(void)
{
  int a = second(T[0].w);
  int b = weight(1, 0);
  CERASTES_CHECK(a == 20 && b == 30 && T[1].w[1] == 0);
  CERASTES_CHECK(T[0].tag[1] == 'b' && T[0].tag[2] == 0 && T[1].tag[0] == 'c' && T[1].tag[2] == 0);
  return (a - 20) + (b - 30);
}
