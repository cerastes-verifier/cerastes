// redefinition after #undef; the one in force is "second"
#define MSG "first"
#undef MSG
#define MSG "second"
char g[] = MSG;
int main(void)
{
    char l[] = MSG;
    return g[0] + l[0] - 230;
}
