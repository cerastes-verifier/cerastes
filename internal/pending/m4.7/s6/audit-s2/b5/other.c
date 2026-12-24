#include <stdio.h>
struct pair { int a; int b; };
struct box { int in; };
struct pair *where(void);
typedef struct box *getter_t(void);
int use(getter_t *);
static struct box *get(void) { struct pair *o = where(); void *v = &o->b; return v; }
int main(void) { int v = use(get); printf("use() = %d (the check says 3)\n", v); return v == 3 ? 0 : 1; }
