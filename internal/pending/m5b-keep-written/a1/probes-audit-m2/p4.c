struct P { int a; int b; };
struct Q { struct P p; int c; };
struct W { struct P p[2]; };
void g(struct P); void gp(const struct P *); void gq(struct Q);
struct P s1 = (struct P){ 11, 12 };
struct Q s2 = { (struct P){ 13, 14 }, 15 };
struct P s3[2] = { (struct P){ 16, 17 }, { 18, 19 } };
struct Q s4 = { .p = (struct P){ 20, 21 }, .c = 22 };
struct P f(int n)
{
    struct P p1 = (struct P){ 31, 32 };
    struct Q q1 = { (struct P){ 33, 34 }, 35 };
    struct P a1[2] = { (struct P){ 36, 37 }, { 38, 39 } };
    struct Q q2 = (struct Q){ (struct P){ 40, 41 }, 42 };
    struct Q q3 = (struct Q){ { 43, 44 }, 45 };
    struct P p2 = ((struct P){ 46, 47 });
    p1 = (struct P){ 51, 52 };
    p1 = ((struct P){ 53, 54 });
    g((struct P){ 55, 56 });
    gp(&(struct P){ 57, 58 });
    gq((struct Q){ (struct P){ 59, 60 }, 61 });
    int v1 = ((struct P){ 62, 63 }).b;
    struct P e1 = (struct P){ };
    struct Q e2 = { (struct P){ }, 64 };
    static struct P st = (struct P){ 65, 66 };
    static struct Q sq = { (struct P){ 67, 68 }, 69 };
    int *ip = (int[2]){ 70, 71 };
    if (n) return ((struct P){ 72, 73 });
    return (struct P){ 74, 75 };
}
