#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int unop_fn(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
typedef int pos_fn(int x) CERASTES_REQUIRES(0 <= x);
static int pos(int x) CERASTES_REQUIRES(0 <= x) { return x / 2; }
typedef void m_fn(void (**cb)(unop_fn **)); typedef void n_fn(void (**cb)(pos_fn **));
void go(m_fn *a, n_fn *b) { a = b; }
