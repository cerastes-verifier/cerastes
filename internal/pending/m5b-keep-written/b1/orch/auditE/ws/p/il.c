#define S_(x) #x
#define XS(x) S_(x)
#define EMPTY
#define LOG(msg, ...) char what[sizeof(#msg)]; __VA_ARGS__
#define CHK(c) (void)(c)
void f(void)
{
    LOG(start, CHK(1 == 1);)
    char b[sizeof(XS(+EMPTY +))];
    char c[sizeof(S_(a b))];
}
