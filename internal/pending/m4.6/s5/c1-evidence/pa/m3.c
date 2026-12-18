// a function-like macro of the same name beside an object-like one
#define MSG "obj"
#undef MSG
#define MSG(x) "fn"
char g[] = MSG(1);
int main(void)
{
    return g[0] - 'f';
}
