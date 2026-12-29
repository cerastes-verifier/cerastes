// expect: error postcondition @ L17
// expect: error postcondition @ L24
// expect: error postcondition @ L31
// expect: error postcondition @ L38
// expect: error postcondition @ L45
// expect: error postcondition @ L52
// mode: c23, c++20; platform: linux
// twin: tests/scalar/config_differ_cpuid_bits.c
// Pins: the twin of config_differ_cpuid_bits: the caller's register holds the neighbouring bit, so that each claim is false and the headers' values are really read.
#include <cerastes.h>
#include <cpuid.h>

int has_sse4_1(unsigned ecx)
    CERASTES_REQUIRES(ecx == 1U << 18)
    CERASTES_ENSURES(r, r == 1)
{
  return (ecx & bit_SSE4_1) != 0U;  // <- fails
}

int has_sse4_2(unsigned ecx)
    CERASTES_REQUIRES(ecx == 1U << 21)
    CERASTES_ENSURES(r, r == 1)
{
  return (ecx & bit_SSE4_2) != 0U;  // <- fails
}

int has_aes(unsigned ecx)
    CERASTES_REQUIRES(ecx == 1U << 24)
    CERASTES_ENSURES(r, r == 1)
{
  return (ecx & bit_AES) != 0U;  // <- fails
}

int has_pclmul(unsigned ecx)
    CERASTES_REQUIRES(ecx == 1U << 0)
    CERASTES_ENSURES(r, r == 1)
{
  return (ecx & bit_PCLMUL) != 0U;  // <- fails
}

int has_fxsave(unsigned edx)
    CERASTES_REQUIRES(edx == 1U << 23)
    CERASTES_ENSURES(r, r == 1)
{
  return (edx & bit_FXSAVE) != 0U;  // <- fails
}

int has_cmpxchg8b(unsigned edx)
    CERASTES_REQUIRES(edx == 1U << 9)
    CERASTES_ENSURES(r, r == 1)
{
  return (edx & bit_CMPXCHG8B) != 0U;  // <- fails
}
