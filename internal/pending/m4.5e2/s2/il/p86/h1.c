/* P86 (h): global initializers with an offset */
struct S { int a[4]; int n; int *pm; };
int g[5];
int h;
int *gp0 = g;               /* h0 baseline decay */
int *gp1 = &g[1];           /* h1 */
int *gp2 = g + 2;           /* h2 */
int *gp3 = &g[5];           /* h3 one past, &g[N] */
int *gp4 = g + 5;           /* h4 */
int *gp5 = &h;              /* h5 baseline */
int *gp6 = &h + 1;          /* h6 one past a scalar */
struct S gs;
int *gm0 = gs.a;            /* h7 member decay */
int *gm1 = &gs.a[2];        /* h8 */
int *gm2 = gs.a + 1;        /* h9 */
int *gm3 = &gs.n;           /* h10 */
int *gm4 = &gs.a[4];        /* h11 one past a member array */
int *garr[2] = { &g[1], g + 3 };   /* h12 array element */
struct S gs2 = { {0}, 0, &g[2] };  /* h13 structure leaf */
long *gl = (long *)&g[1];   /* h14 cast: not a plain address? */
int *gneg = &g[-1];         /* h15 */
void f(void)
{
  static int *sp = &g[1];   /* h16 static local */
  static int *sq = g + 4;   /* h17 */
  (void)sp; (void)sq;
}
int main(void) { return 0; }
