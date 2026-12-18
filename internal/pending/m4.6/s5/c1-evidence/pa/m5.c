// a macro invoked by another macro's expansion; a body that is not quoted literals; a comment in the body
#define INNER "in"
#define OUTER INNER
#define EXPR ("p")
#define CMT "c" /* x */ "d"
char a[] = OUTER;
char b[] = EXPR;
char c[] = CMT;
int main(void)
{
    return a[0] + b[0] + c[0];
}
