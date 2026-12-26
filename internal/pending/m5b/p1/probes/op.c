void f(int *p, int i, int n, int d) {
#include <t_op.h>
("GCC ivdep")
 while (i < n) { p[i] = p[i - d]; i++; }
}
