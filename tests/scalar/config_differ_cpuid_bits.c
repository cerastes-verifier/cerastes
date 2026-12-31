// expect: verified
// expect: native-ok
// mode: c23, c++20; platform: linux
// Pins: record 0011 (6): the bits of leaf 1 that <cpuid.h> names alike in gcc's and clang's header are read, applied to a register value that the caller gives: `bit_SSE4_1`, `bit_SSE4_2`, `bit_AES`, `bit_PCLMUL` (ECX), `bit_FXSAVE`, `bit_CMPXCHG8B` (EDX).
#include <cerastes.h>
#include <cpuid.h>

int has_sse4_1(unsigned ecx)
    CERASTES_REQUIRES(ecx == 1U << 19)
    CERASTES_ENSURES(r, r == 1)
{
  return (ecx & bit_SSE4_1) != 0U;
}

int has_sse4_2(unsigned ecx)
    CERASTES_REQUIRES(ecx == 1U << 20)
    CERASTES_ENSURES(r, r == 1)
{
  return (ecx & bit_SSE4_2) != 0U;
}

int has_aes(unsigned ecx)
    CERASTES_REQUIRES(ecx == 1U << 25)
    CERASTES_ENSURES(r, r == 1)
{
  return (ecx & bit_AES) != 0U;
}

int has_pclmul(unsigned ecx)
    CERASTES_REQUIRES(ecx == 1U << 1)
    CERASTES_ENSURES(r, r == 1)
{
  return (ecx & bit_PCLMUL) != 0U;
}

int has_fxsave(unsigned edx)
    CERASTES_REQUIRES(edx == 1U << 24)
    CERASTES_ENSURES(r, r == 1)
{
  return (edx & bit_FXSAVE) != 0U;
}

int has_cmpxchg8b(unsigned edx)
    CERASTES_REQUIRES(edx == 1U << 8)
    CERASTES_ENSURES(r, r == 1)
{
  return (edx & bit_CMPXCHG8B) != 0U;
}
