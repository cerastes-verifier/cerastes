#include <cerastes.h>
#pragma push_macro("bit_SSE42")
#include <cpuid.h>
#pragma pop_macro("bit_SSE42")
int f(void) CERASTES_ENSURES(r, r == 0) {
#if bit_SSE4_2
  return 1;
#else
  return 0;
#endif
}
int main(void) { return f(); }
