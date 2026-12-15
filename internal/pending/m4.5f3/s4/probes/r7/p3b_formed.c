#define CAT3(a,b,c) a ## b ## c
#define LQ CAT3(1, , 'a')
#define N 7
int x = LQ;
