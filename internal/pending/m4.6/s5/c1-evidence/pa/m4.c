// a definition inside a skipped #if group
#define MSG "live"
#if 0
#undef MSG
#define MSG "skipped"
#endif
char g[] = MSG;
int main(void)
{
    return g[0] - 'l';
}
