#include <cerastes.h>
struct S3 { char a[3]; };
int f(void) CERASTES_ENSURES(r, r == 4) { return (int)_Alignof(_Atomic(struct S3)); }
int main(void) { return f(); }
