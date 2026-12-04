// audit C-b, the orchestrator's addendum (1): the kept-fraction caller at an offset and its controls
#include <cerastes.h>
void keep_slot(const int *x) CERASTES_REQUIRES(cerastes_reads(*x)) CERASTES_ENSURES(cerastes_live(x)) { (void)x; }
void pk(const int *p, const int *q, int n) CERASTES_REQUIRES(1 <= n && n <= 100 && cerastes_reads_range(p + 2, n) && cerastes_reads_range(q + 1, n)) CERASTES_ENSURES(cerastes_reads_range(p + 2, n) && cerastes_reads_range(q + 1, n));
void pk_same(const int *p, const int *q, int n) CERASTES_REQUIRES(1 <= n && n <= 100 && cerastes_reads_range(p + 1, n) && cerastes_reads_range(q + 1, n)) CERASTES_ENSURES(cerastes_reads_range(p + 1, n) && cerastes_reads_range(q + 1, n));
void pk0(const int *a, const int *b, int n) CERASTES_REQUIRES(1 <= n && n <= 100 && cerastes_reads_range(a, n) && cerastes_reads_range(b, n)) CERASTES_ENSURES(cerastes_reads_range(a, n) && cerastes_reads_range(b, n));
void f_meet(const int *p, int n) CERASTES_REQUIRES(2 < n && n <= 100 && cerastes_reads_range(p + 1, n)) { keep_slot(&p[2]);
  pk(p, p, 2); /* L8: the session's program: p[2..4) and p[1..3); the kept slot 2 is the FIRST slot of p[2..4) */
}
void f_same(const int *p, int n) CERASTES_REQUIRES(2 < n && n <= 100 && cerastes_reads_range(p + 1, n)) { keep_slot(&p[2]);
  pk_same(p, p, 2); /* L11: control A, at an offset: p[1..3) twice; the kept slot 2 is the first slot of neither */
}
void f_zero_meet(const int *p, int n) CERASTES_REQUIRES(2 < n && n <= 100 && cerastes_reads_range(p, n)) { keep_slot(&p[1]);
  pk0(p + 1, p, 2); /* L14: control B, no offset in any contract: p[1..3) and p[0..2); the kept slot 1 is the FIRST slot of p[1..3) */
}
void f_zero_same(const int *p, int n) CERASTES_REQUIRES(2 < n && n <= 100 && cerastes_reads_range(p, n)) { keep_slot(&p[1]);
  pk0(p, p, 2); /* L17: control C, the zero-offset pin's shape: p[0..2) twice; the kept slot 1 is the first slot of neither */
}
void f_meet_kept3(const int *p, int n) CERASTES_REQUIRES(3 < n && n <= 100 && cerastes_reads_range(p + 1, n)) { keep_slot(&p[3]);
  pk(p, p, 2); /* L20: control D: the kept slot 3 is the second slot of p[2..4) only: one range's amount, taken from the full slot 2 */
}
void f_meet_twice(const int *p, int n) CERASTES_REQUIRES(2 < n && n <= 100 && cerastes_reads_range(p + 1, n)) { keep_slot(&p[2]); keep_slot(&p[2]);
  pk(p, p, 2); /* L23: control E: slot 2 kept twice */
}
