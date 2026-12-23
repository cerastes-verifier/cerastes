#include <cerastes.h>
#include <stddef.h>
typedef void hook_fn(void) CERASTES_ENSURES(true);
void set_hook(hook_fn *h) CERASTES_ENSURES(true); /* another file keeps it */
void fire(void) CERASTES_ENSURES(true);           /* and calls it */
void again(void) { fire(); }
int main(void) { set_hook(again); fire(); return 0; }
