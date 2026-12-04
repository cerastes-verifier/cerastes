// audit C-a item 9: can a C program reach the lowering with a range atom at a non-zero offset, or an item 10 argument form? Each must be a rejection (never exit 3, never verified)
#include <cerastes.h>
// (line kept for numbering)
void e01(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p + 1, n)) { (void)p; }                    // L4
void e02(int *p, int n) CERASTES_REQUIRES(n > 0) CERASTES_ENSURES(cerastes_owns_range(p + 1, n)) { (void)p; }      // L5 partnerless
void e03(int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(&p[1], n)) { (void)p; }                   // L6
void e04(int *p, int n) CERASTES_REQUIRES(cerastes_owns(p[1])) { (void)p; }                              // L7
void e05(int *p, int n) CERASTES_REQUIRES(cerastes_owns(*(p + 1))) { (void)p; }                          // L8
void e06(int *p, int i) CERASTES_REQUIRES(cerastes_reads(p[i])) { (void)p; }                             // L9
void e07(int *p, int c) CERASTES_REQUIRES((c ? cerastes_owns(p[1]) : 1)) { (void)p; }                    // L10 guarded
void e08(int *p, int n);
void e08(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p + 1, n));                                // L12 a later declaration carries it
void e09(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p + (n - n + 1), n)) { (void)p; }          // L13 an offset that is not a literal
void e10(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p + (1 - 1), n)) { (void)p; }              // L14 an offset that folds to zero: accepted as owns_range(p, n)?
void e11(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p + (n - n), n)) { (void)p; }              // L15 zero by value, not by form
void e12(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p + 0u, n)) { (void)p; }                   // L16 unsigned zero
void e13(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p + (long)0, n)) { (void)p; }              // L17 an explicit cast of zero
void e14(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p + -0, n)) { (void)p; }                   // L18 -0
void e15(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p + false, n)) { (void)p; }                // L19 bool zero
