typedef unsigned long u64;
u64 f1(u64 a) { u64 r; [[foo::bar(r == a)]] __asm__("" : "=r"(r) : "0"(a)); return r; }
u64 f2(u64 a) { u64 r; __attribute__((unused)) __asm__("" : "=r"(r) : "0"(a)); return r; }
