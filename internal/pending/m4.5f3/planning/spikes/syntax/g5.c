// a C spelling whose stand-in for other compilers is "pointer to const T"
#include <stddef.h>
#define cerastes_seq(T) __typeof__(const T *)
const void *cerastes_seq_empty_(void);
const void *cerastes_seq_concat_(const void *, const void *);
const void *cerastes_seq_of_(int, ...);
size_t cerastes_seq_len(const void *);
#define cerastes_seq_empty(T) ((cerastes_seq(T))cerastes_seq_empty_())
#define cerastes_seq_concat(a, b) ((__typeof__(a))cerastes_seq_concat_((a), (b)))
#define cerastes_seq_drop(a, n) ((a) + (n))

struct node { struct node *next; int value; };

inline cerastes_seq(int) values(const struct node *n)
{
    return n == NULL ? cerastes_seq_empty(int)
                     : cerastes_seq_concat((cerastes_seq(int))cerastes_seq_of_(1, n->value), values(n->next));
}
inline int sum(cerastes_seq(int) s)
{
    return cerastes_seq_len(s) == 0 ? 0 : s[0] + sum(cerastes_seq_drop(s, 1));
}
int total(const struct node *n)
{
    int r = 0;
    for (; n != NULL; n = n->next) { r += n->value; }
    return r;
}
int main(void) { struct node a = {NULL, 2}; return total(&a) - 2; }
