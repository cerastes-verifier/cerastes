typedef unsigned long u64;
u64 vb(u64 a) { u64 r; __asm__("" : "=r"(r) : "0"(a)); return r; }
void tsc(unsigned *lo, unsigned *hi) { unsigned a, d; __asm__("rdtsc" : "=a"(a), "=d"(d)); *lo = a; *hi = d; }
void cpu(unsigned leaf, unsigned sub, unsigned *regs) {
  __asm__("cpuid" : "=a"(regs[0]), "=b"(regs[1]), "=c"(regs[2]), "=d"(regs[3]) : "0"(leaf), "2"(sub)); }
void ma(u64 *rp, const u64 *ap, u64 w, u64 *cp) {
  register u64 high, low; u64 carry = *cp;
  __asm__("mulq %3" : "=a"(low), "=d"(high) : "a"(w), "m"(ap[0]) : "cc");
  __asm__("addq %2,%0; adcq %3,%1" : "+r"(carry), "+d"(high) : "a"(low), "g"(0) : "cc");
  __asm__("addq %2,%0; adcq %3,%1" : "+m"(rp[0]), "+d"(high) : "r"(carry), "g"(0) : "cc");
  *cp = high; }
u64 addw(u64 *rp, const u64 *ap, const u64 *bp, int n) {
  u64 ret; unsigned long i = 0; if (n <= 0) return 0;
  __asm__ volatile("subq %0,%0\n1: movq (%4,%2,8),%0\n adcq (%5,%2,8),%0\n movq %0,(%3,%2,8)\n lea 1(%2),%2\n dec %1\n jnz 1b\n sbbq %0,%0\n"
    : "+c"(n), "+a"(ret), "+r"(i) : "r"(rp), "r"(ap), "r"(bp) : "cc", "memory");
  return ret & 1; }
void pz(void) { __asm__("pause"); __asm__ volatile("mfence" : : : "memory"); }
