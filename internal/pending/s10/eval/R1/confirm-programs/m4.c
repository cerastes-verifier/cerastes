typedef void fn(void);
fn die;
fn tick;
__attribute__((noreturn)) void die(void);
int main(void)
{
    int a[1] = {0};
    int i = 5;
    tick();
    return a[i];
}
