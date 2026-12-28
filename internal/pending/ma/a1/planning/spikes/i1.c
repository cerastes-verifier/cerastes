#include <immintrin.h>
unsigned char f_adc(unsigned char c, unsigned long long a, unsigned long long b, unsigned long long *o) { return _addcarry_u64(c, a, b, o); }
unsigned char f_sbb(unsigned char c, unsigned long long a, unsigned long long b, unsigned long long *o) { return _subborrow_u64(c, a, b, o); }
unsigned long long f_mulx(unsigned long long a, unsigned long long b, unsigned long long *hi) { return _mulx_u64(a, b, hi); }
unsigned long long f_lz(unsigned long long x) { return _lzcnt_u64(x); }
unsigned long long f_tz(unsigned long long x) { return _tzcnt_u64(x); }
unsigned long long f_pdep(unsigned long long x, unsigned long long m) { return _pdep_u64(x, m); }
unsigned long long f_pext(unsigned long long x) { return _pext_u64(x, 0xFF00ull); }
unsigned long long f_tsc(void) { return __rdtsc(); }
int f_rand(unsigned long long *p) { return _rdrand64_step(p); }
unsigned long long f_cst(void) { return _pdep_u64(1ull, 3ull); }
