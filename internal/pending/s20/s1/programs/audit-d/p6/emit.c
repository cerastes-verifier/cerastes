// emission time
#include <cerastes.h>
struct B { int m0; int m1; int m2; int m3; int m4; int m5; int m6; int m7; int m8; int m9; int m10; int m11; int m12; int m13; int m14; int m15; int m16; int m17; int m18; int m19; int m20; int m21; int m22; int m23; int m24; int m25; int m26; int m27; int m28; int m29; int m30; int m31; int m32; int m33; int m34; int m35; int m36; int m37; int m38; int m39; };
void f(int *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(cerastes_owns(*p)) { *p = 1; }
int tail(void)
{
  int z = 0;
  struct B v[4] = {{0}};
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4)
  {
    CERASTES_INVARIANT(1 <= i && i <= 4)
    CERASTES_DECREASES(4 - i)
    while (i < 4)
    {
      CERASTES_INVARIANT(1 <= i && i <= 4)
      CERASTES_DECREASES(4 - i)
      while (i < 4)
      {
        CERASTES_INVARIANT(1 <= i && i <= 4)
        CERASTES_DECREASES(4 - i)
        while (i < 4)
        {
          CERASTES_INVARIANT(1 <= i && i <= 4)
          CERASTES_DECREASES(4 - i)
          while (i < 4)
          {
            CERASTES_INVARIANT(1 <= i && i <= 4)
            CERASTES_DECREASES(4 - i)
            while (i < 4)
            {
              CERASTES_INVARIANT(1 <= i && i <= 4)
              CERASTES_DECREASES(4 - i)
              while (i < 4)
              {
                CERASTES_INVARIANT(1 <= i && i <= 4)
                CERASTES_DECREASES(4 - i)
                while (i < 4)
                {
                  v[i].m0 = i; f(&z);
                  v[i].m1 = i; f(&z);
                  v[i].m2 = i; f(&z);
                  v[i].m3 = i; f(&z);
                  v[i].m4 = i; f(&z);
                  v[i].m5 = i; f(&z);
                  v[i].m6 = i; f(&z);
                  v[i].m7 = i; f(&z);
                  v[i].m8 = i; f(&z);
                  v[i].m9 = i; f(&z);
                  v[i].m10 = i; f(&z);
                  v[i].m11 = i; f(&z);
                  v[i].m12 = i; f(&z);
                  v[i].m13 = i; f(&z);
                  v[i].m14 = i; f(&z);
                  v[i].m15 = i; f(&z);
                  v[i].m16 = i; f(&z);
                  v[i].m17 = i; f(&z);
                  v[i].m18 = i; f(&z);
                  v[i].m19 = i; f(&z);
                  v[i].m20 = i; f(&z);
                  v[i].m21 = i; f(&z);
                  v[i].m22 = i; f(&z);
                  v[i].m23 = i; f(&z);
                  v[i].m24 = i; f(&z);
                  v[i].m25 = i; f(&z);
                  v[i].m26 = i; f(&z);
                  v[i].m27 = i; f(&z);
                  v[i].m28 = i; f(&z);
                  v[i].m29 = i; f(&z);
                  v[i].m30 = i; f(&z);
                  v[i].m31 = i; f(&z);
                  v[i].m32 = i; f(&z);
                  v[i].m33 = i; f(&z);
                  v[i].m34 = i; f(&z);
                  v[i].m35 = i; f(&z);
                  v[i].m36 = i; f(&z);
                  v[i].m37 = i; f(&z);
                  v[i].m38 = i; f(&z);
                  v[i].m39 = i; f(&z);
                  i++;
                }
              }
            }
          }
        }
      }
    }
  }
  return 0;
}
