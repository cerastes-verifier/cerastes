#include <cerastes.h>
// the in-line form of _mulx_u64(a, b, &hi) and of _addcarry_u64(c, a, b, &out): operands once into temporaries, then the store, then the value
unsigned long long mulx_shape(unsigned long long a, unsigned long long b, unsigned long long *hi CERASTES_MUST_INIT)
    CERASTES_REQUIRES(cerastes_owns(*hi))
    CERASTES_ENSURES(r, cerastes_owns(*hi) && ((unsigned __int128)*hi << 64) + r == (unsigned __int128)a * b)
{
  unsigned __int128 t;
  return (t = (unsigned __int128)a * b, *hi = (unsigned long long)(t >> 64), (unsigned long long)(t & 18446744073709551615ull));
}
unsigned char adc_shape(unsigned char c, unsigned long long a, unsigned long long b, unsigned long long *out CERASTES_MUST_INIT)
    CERASTES_REQUIRES(cerastes_owns(*out))
    CERASTES_ENSURES(r, cerastes_owns(*out) && r <= 1 &&
        ((unsigned __int128)r << 64) + *out == (unsigned __int128)a + b + (c != 0 ? 1 : 0))
{
  unsigned __int128 t;
  return (t = (unsigned __int128)a + b + (c != 0 ? 1 : 0), *out = (unsigned long long)(t & 18446744073709551615ull), (unsigned char)(t >> 64));
}
// a two-limb addition, as bignum code writes it: the 128-bit sum, with the carry out of the top limb
unsigned char add2(unsigned long long a0, unsigned long long a1, unsigned long long b0, unsigned long long b1,
                   unsigned long long *r0 CERASTES_MUST_INIT, unsigned long long *r1 CERASTES_MUST_INIT)
    CERASTES_REQUIRES(cerastes_owns(*r0) && cerastes_owns(*r1))
    CERASTES_ENSURES(r, cerastes_owns(*r0) && cerastes_owns(*r1) && r <= 1 &&
        ((unsigned __int128)a0 + b0 <= 18446744073709551615ull && (unsigned __int128)a1 + b1 <= 18446744073709551615ull
             ? r == 0 && *r0 == a0 + b0 && *r1 == a1 + b1
             : true))
{
  unsigned char c = adc_shape(0, a0, b0, r0);
  return adc_shape(c, a1, b1, r1);
}
