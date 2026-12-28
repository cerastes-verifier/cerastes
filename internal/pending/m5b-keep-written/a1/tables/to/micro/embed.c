int small(void)
{
    int a[] = {
#embed "o4.bin" prefix(0,) suffix(,9)
    };
    int b[] = {
#embed "o4.bin" if_empty(1)
    };
    return a[0] + b[0];
}
