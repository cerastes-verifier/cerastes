typedef void fn(void);
fn tick;
__attribute__((noreturn)) fn die;
int main(void)
{
    int a[1] = {0};
    int i = 5;
    tick();
    return a[i];
}
