typedef int query(void);
query getpid;
query stop;
__attribute__((noreturn)) int stop(void);
int main(void)
{
    int a[1] = {0};
    int i = 5;
    getpid();
    return a[i];
}
