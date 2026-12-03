// expect: verified
int main(void)
{
    int a[3] = {0, 0, 0};
    int *p = &a[1];
    p[-1] = p[-1]++;
    return 0;
}
