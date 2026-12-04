// audit C-a item 1: partner pairs across spellings: each function must be REJECTED (never matched)
#include <cerastes.h>
void m1(int *p) CERASTES_REQUIRES(cerastes_owns(p[0])) CERASTES_ENSURES(cerastes_owns_range(p, 1)) { (void)p; }          // L3
void m2(int *p) CERASTES_REQUIRES(cerastes_owns_range(p, 1)) CERASTES_ENSURES(cerastes_owns(p[0])) { (void)p; }          // L4
void m3(int *p) CERASTES_REQUIRES(cerastes_owns_range(p, 2)) CERASTES_ENSURES(cerastes_owns(p[0])) { (void)p; }          // L5
void m4(int *p) CERASTES_REQUIRES(cerastes_owns(p[0])) CERASTES_ENSURES(cerastes_reads(p[0])) { (void)p; }               // L6 reads against owns
void m5(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n)) CERASTES_ENSURES(cerastes_owns_range(p, n + 0)) { (void)p; }   // L7 another count
void m6(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n)) CERASTES_ENSURES(cerastes_owns_range(p + 1, n)) { (void)p; }   // L8
void m7(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p + 1, n)) CERASTES_ENSURES(cerastes_owns_range(p, n)) { (void)p; }   // L9
void m8(int *p, long n) CERASTES_REQUIRES(cerastes_owns_range(p, n)) CERASTES_ENSURES(cerastes_owns_range(p, (int)n)) { (void)p; } // L10
void m9(int *p) CERASTES_REQUIRES(cerastes_owns_range(p, 1)) CERASTES_ENSURES(cerastes_owns_range(p, 1L)) { (void)p; }   // L11 int 1 against long 1
void m10(int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n)) CERASTES_ENSURES(cerastes_owns_range(p, n)) { (void)p; }     // L12
