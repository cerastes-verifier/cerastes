// bench-expect c23: refused ; refused
// bench-expect c++20: refused ; refused
// bench-witness: none
// A union: a form that the tool does not support.
union word
{
    int i;
    unsigned u;
};

int main(void)
{
    union word w;
    w.i = 0;
    return w.i;
}
