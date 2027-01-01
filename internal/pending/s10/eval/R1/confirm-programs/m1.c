[[noreturn]] void die(void);
__typeof__(die) tick;
int main(void)
{
    int a[1] = {0};
    int i = 5;
    tick();
    return a[i];
}
