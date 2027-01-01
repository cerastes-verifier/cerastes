#include <cerastes.h>
struct s
{
    int a;
    int b;
};
int main(void)
{
    struct s *p = &(struct s){1, 2};
    int r = p->b;
    return r - 2;
}
