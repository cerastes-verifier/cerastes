#include <cerastes.h>
#include <stddef.h>

int first(const int *a) CERASTES_REQUIRES(cerastes_reads(*a)) { return *a; }
int use(int (*f)(const int a[])) { return f == NULL; }
int main(void) { return use(NULL); }
