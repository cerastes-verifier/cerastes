#include <cerastes.h>

struct U {
  int n;
  long m[2][2];
};

struct P {
  int x;
  long a[2];
};

struct Q {
  int x;
  long y;
};

long gm[2][3];
U gu;
P gp;
Q gq[2];
P gpa[2];

int main()
{
  CERASTES_CHECK(gm[1][2] <= 9223372036854775807L && gu.m[1][1] <= 9223372036854775807L && gp.a[1] <= 9223372036854775807L && gq[1].y <= 9223372036854775807L && gpa[1].a[1] <= 9223372036854775807L);
  return 0;
}
