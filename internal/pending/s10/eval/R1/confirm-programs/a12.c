#include <cerastes.h>
typedef void fn(void);
static inline _Noreturn fn g;
static inline void g(void)
{
}
int main(void)
{
    g();
    return 0;
}
