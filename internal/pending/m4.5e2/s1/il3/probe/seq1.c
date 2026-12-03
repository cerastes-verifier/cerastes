// expect: verified
int main(void)
{
    int a[3] = {0, 0, 0};
    int kk = 1;
    int jj = 1;
    a[kk] = a[jj]++;
    return 0;
}
