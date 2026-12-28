#include <cerastes.h>
#include <limits.h>
#include <stdint.h>
#if LLONG_WIDTH != 64 || BOOL_WIDTH != 1 || INT_WIDTH != 32 || UINT64_WIDTH != 64
#error w
#endif
#include <stdatomic.h>
#if ATOMIC_INT_LOCK_FREE != 2
#error a
#endif
#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 202311L
int k(void) CERASTES_ENSURES(r, r == LLONG_WIDTH + ULLONG_WIDTH) { return 128; }
#endif
int main(void) { return 0; }
