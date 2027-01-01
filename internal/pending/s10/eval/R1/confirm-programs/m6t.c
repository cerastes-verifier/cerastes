#include <cerastes.h>
typedef void fn(void);
fn die;
fn tick;
void tick(void) CERASTES_REQUIRES(1 == 1);
int main(void)
{
    int a[1] = {0};
    int i = 5;
    tick();
    return a[i];
}
