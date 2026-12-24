#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int unop_fn(int);
typedef void v_fn(unop_fn **t);
static void look(unop_fn **t) { }
static int inc(int x) { return x; }
static unop_fn *const table[1] = {inc};
int use(void) { v_fn *p = look; p(table); return 0; }
