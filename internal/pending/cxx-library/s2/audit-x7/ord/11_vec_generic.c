#include <cerastes.h>
#include <stddef.h>
#include <string.h>
#include <stdlib.h>
#define VEC(T) struct vec_##T
#define VEC_DECL(T) VEC(T) { size_t size; size_t cap; T v[4]; };     static size_t vec_##T##_size(const VEC(T)* p) CERASTES_REQUIRES(__owns(p)) { return p->size; }
#define int_t int
struct vec_int { size_t size; int v[4]; };
#define vec_size(T, p) vec_##T##_size(p)
static size_t vec_int_size(struct vec_int s) { return s.size; }
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
