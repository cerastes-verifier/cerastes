#define LP ("GCC ivdep")
void f(int *p, int i, int n, int d) {
#include <t_op.h>
LP
 while (i < n) { p[i] = p[i - d]; i++; }
}
