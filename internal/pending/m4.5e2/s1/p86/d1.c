/* P86 (d): row pointer and pointer to structures */
struct P { int x; int y; };
int f(int (*rows)[3], struct P *ps, int i)
{
  int x = 0;
  int (*r)[3];
  r = rows + 1;          /* d1 row pointer + const */
  r = rows + i;          /* d2 */
  r = i + rows;          /* d3 */
  r = &rows[i];          /* d4 baseline: &a[i] on a row pointer */
  x += rows[1][2];       /* d5 */
  x += (*(rows + 1))[2]; /* d6 */
  x += (rows + i)[0][1]; /* d7 */
  struct P *q;
  q = ps + 1;            /* d8 */
  q = ps + i;            /* d9 */
  q = &ps[i];            /* d10 baseline */
  x += (ps + i)->x;      /* d11 */
  x += (*(ps + i)).y;    /* d12 */
  q = ps - 1;            /* d13 */
  long n = q - ps;       /* d14 pdiff of structure pointers */
  x += (int)n;
  return x;
}
int main(void) { return 0; }
