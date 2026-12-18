// a macro defined twice (the second definition in force)
#define MSG "one"
#define MSG "two"
char g[] = MSG;
int main(void)
{
    return g[0] - 't';
}
