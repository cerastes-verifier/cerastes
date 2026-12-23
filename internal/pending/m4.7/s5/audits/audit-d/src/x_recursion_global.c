#include <cerastes.h>
#include <stddef.h>
static void (*hook)(void);
static void again(void) CERASTES_REQUIRES(cerastes_reads(hook)) CERASTES_ENSURES(cerastes_reads(hook)) { if (hook != NULL) { hook(); } }
static void leaf(void) { }
int main(void) { hook = leaf; again(); return 0; }
